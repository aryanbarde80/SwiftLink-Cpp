#include "crow.h"
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <random>
#include <chrono>
#include <mutex>
#include <regex>

/**
 * URL Shortener Backend
 * Framework: Crow (C++ Micro-framework)
 * Storage: In-memory (unordered_map) with Thread Safety
 */

class URLShortener {
private:
    const std::string BASE62 = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    std::unordered_map<std::string, std::string> codeToUrl;
    std::unordered_map<std::string, std::string> urlToCode;
    std::unordered_map<std::string, int> clickCounts;
    std::mutex mtx;
    std::mt19937 rng;

    std::string generateCode(int length = 6) {
        std::string code;
        std::uniform_int_distribution<int> dist(0, BASE62.size() - 1);
        for (int i = 0; i < length; ++i) {
            code += BASE62[dist(rng)];
        }
        return code;
    }

    bool isValidUrl(const std::string& url) {
        // Simple regex for URL validation
        const std::regex url_regex(
            R"(^https?:\/\/(www\.)?[-a-zA-Z0-9@:%._\+~#=]{1,256}\.[a-zA-Z0-9()]{1,6}\b([-a-zA-Z0-9()@:%_\+.~#?&//=]*)$)",
            std::regex_constants::icase
        );
        return std::regex_match(url, url_regex);
    }

public:
    URLShortener() : rng(std::chrono::steady_clock::now().time_since_epoch().count()) {}

    std::string shorten(const std::string& longUrl) {
        if (!isValidUrl(longUrl)) return "";

        std::lock_guard<std::mutex> lock(mtx);
        
        // If already shortened, return existing code
        if (urlToCode.find(longUrl) != urlToCode.end()) {
            return urlToCode[longUrl];
        }

        // Generate unique code
        std::string code;
        do {
            code = generateCode();
        } while (codeToUrl.find(code) != codeToUrl.end());

        codeToUrl[code] = longUrl;
        urlToCode[longUrl] = code;
        clickCounts[code] = 0;
        
        return code;
    }

    std::string getOriginalUrl(const std::string& code) {
        std::lock_guard<std::mutex> lock(mtx);
        if (codeToUrl.find(code) != codeToUrl.end()) {
            clickCounts[code]++;
            return codeToUrl[code];
        }
        return "";
    }

    int getClicks(const std::string& code) {
        std::lock_guard<std::mutex> lock(mtx);
        if (clickCounts.find(code) != clickCounts.end()) {
            return clickCounts[code];
        }
        return -1;
    }
};

int main() {
    crow::SimpleApp app;
    URLShortener shortener;

    // Serve static files from "public" directory
    CROW_ROUTE(app, "/")
    ([](const crow::request&, crow::response& res) {
        res.set_static_file_info("public/index.html");
        res.end();
    });

    // API: Shorten URL
    CROW_ROUTE(app, "/shorten").methods(crow::HTTPMethod::POST)
    ([&shortener](const crow::request& req) {
        auto x = crow::json::load(req.body);
        if (!x || !x.has("url")) {
            return crow::response(400, "Invalid JSON or missing 'url' field");
        }

        std::string longUrl = x["url"].s();
        std::string code = shortener.shorten(longUrl);

        if (code.empty()) {
            return crow::response(400, "Invalid URL format");
        }

        crow::json::wvalue res;
        res["shortCode"] = code;
        res["status"] = "success";
        return crow::response(res);
    });

    // API: Get Stats
    CROW_ROUTE(app, "/stats/<string>")
    ([&shortener](std::string code) {
        int clicks = shortener.getClicks(code);
        if (clicks == -1) {
            return crow::response(404, "Short code not found");
        }

        crow::json::wvalue res;
        res["clicks"] = clicks;
        res["code"] = code;
        return crow::response(res);
    });

    // Redirect: GET /<shortCode>
    CROW_ROUTE(app, "/<string>")
    ([&shortener](const crow::request&, crow::response& res, std::string code) {
        // Skip static file routes if they were here
        if (code == "style.css" || code == "script.js" || code == "favicon.ico") {
            res.set_static_file_info("public/" + code);
            res.end();
            return;
        }

        std::string originalUrl = shortener.getOriginalUrl(code);
        if (originalUrl.empty()) {
            res.code = 404;
            res.write("Short URL not found");
            res.end();
        } else {
            res.code = 302;
            res.set_header("Location", originalUrl);
            res.end();
        }
    });

    // Use PORT environment variable for Render/Heroku, default to 8080
    auto port_str = std::getenv("PORT");
    int port = port_str ? std::stoi(port_str) : 8080;
    
    std::cout << "Server starting on port " << port << std::endl;
    app.port(port).multithreaded().run();
}
