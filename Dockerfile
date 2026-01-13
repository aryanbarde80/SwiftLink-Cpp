# Build stage
FROM ubuntu:22.04 AS builder

# Avoid prompts from apt
ENV DEBIAN_FRONTEND=noninteractive

# Install build dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    wget \
    libasio-dev \
    libboost-system-dev \
    libssl-dev \
    && rm -rf /var/lib/apt/lists/*

# Install Crow
RUN wget https://github.com/CrowCpp/Crow/releases/download/v1.0+5/crow-v1.0+5.deb \
    && dpkg -i crow-v1.0+5.deb \
    && rm crow-v1.0+5.deb

WORKDIR /app
COPY . .

# Compile the application
RUN g++ -std=c++17 -O3 main.cpp -lpthread -lboost_system -o main

# Run stage
FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    libboost-system1.74.0 \
    libssl3 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY --from=builder /app/main .
COPY --from=builder /app/public ./public

# Render uses the PORT environment variable
EXPOSE 8080

CMD ["./main"]
