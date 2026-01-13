# 🚀 SwiftLink: Premium C++ URL Shortener

SwiftLink is a high-performance, production-ready URL shortener built with a **C++ backend** and a **modern Glassmorphism UI**. It's designed for speed, security, and a premium user experience.

---

## ✨ Key Features

-   **⚡ High Performance**: Built with the Crow C++ micro-framework for minimal latency and high throughput.
-   **💎 Premium UI/UX**: Modern glassmorphism design with smooth animations, responsive layout, and dark-mode aesthetics.
-   **🔗 Base62 Encoding**: Generates short, unique, and clean URLs (a-z, A-Z, 0-9).
-   **📊 Real-time Analytics**: Integrated click counter for every shortened link.
-   **🛡️ Thread-Safe**: Robust in-memory storage using `std::unordered_map` with mutex protection for concurrent access.
-   **🐳 Cloud Ready**: Pre-configured with a `Dockerfile` for Render and `.replit` for Replit deployment.

---

## 🛠️ Tech Stack

| Component | Technology |
| :--- | :--- |
| **Backend** | C++17, Crow Framework, Asio |
| **Frontend** | HTML5, CSS3 (Glassmorphism), Vanilla JS (ES6+) |
| **Deployment** | Docker, Render, Replit |
| **Storage** | In-memory (Extensible to SQLite/PostgreSQL) |

---

## 🚀 Deployment Guide

### Option 1: Deploying on Render (Recommended)
Render is ideal for permanent hosting using the provided `Dockerfile`.

1.  **Push to GitHub**: Create a new repository and push all project files.
2.  **Create Web Service**: On [Render](https://dashboard.render.com), click **New +** and select **Web Service**.
3.  **Connect Repository**: Select your GitHub repo.
4.  **Runtime**: Render will automatically detect the `Dockerfile`.
5.  **Environment**: Ensure the `PORT` environment variable is handled (the code does this automatically).
6.  **Deploy**: Click **Create Web Service**.

### Option 2: Deploying on Replit
Perfect for quick testing and development.

1.  **Import**: Create a new C++ Repl and upload the files.
2.  **Run**: Click the **Run** button. Replit will use the `.replit` and `replit.nix` files to install dependencies and start the server.

---

## 📂 Project Structure

```text
.
├── main.cpp            # C++ Backend (Crow Server & Logic)
├── Dockerfile          # Docker configuration for Render
├── replit.nix          # Replit dependency management
├── .replit             # Replit run configuration
├── README.md           # Project documentation
└── public/             # Frontend assets
    ├── index.html      # Premium UI structure
    ├── style.css       # Glassmorphism styling
    └── script.js       # Frontend logic & API calls
```

---

## 📡 API Endpoints

### 1. Shorten URL
-   **Endpoint**: `POST /shorten`
-   **Payload**: `{"url": "https://your-long-link.com"}`
-   **Response**: `{"shortCode": "aB3dE6", "status": "success"}`

### 2. Redirect
-   **Endpoint**: `GET /<shortCode>`
-   **Action**: Redirects to the original long URL.

### 3. Statistics
-   **Endpoint**: `GET /stats/<shortCode>`
-   **Response**: `{"clicks": 42, "code": "aB3dE6"}`

---

## 🏗️ Architecture Overview

The backend is built around a `URLShortener` class that encapsulates the core logic:
-   **Validation**: Uses Regex to ensure only valid URLs are processed.
-   **Generation**: A thread-safe Base62 generator creates unique 6-character codes.
-   **Concurrency**: Uses `std::lock_guard` to ensure data integrity across multiple threads.
-   **Static Serving**: Crow is configured to serve the `public/` directory for the frontend.

---

## 📝 License
This project is open-source and available under the MIT License.
