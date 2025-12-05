#include "server.h"
#include "client_handler.h"
#include "logger.h"

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <thread>
#include <cstring>      // memset
#include <algorithm>   

Server::Server()
    : server_fd_(-1), running_(false) {}

Server::~Server() {
    if (server_fd_ != -1) {
        close(server_fd_);
    }
}

bool Server::start(int port) {
    server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd_ < 0) {
        Logger::error("Failed to create socket");
        return false;
    }

    int opt = 1;
    setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY; 
    addr.sin_port = htons(port);

    if (bind(server_fd_, (sockaddr*)&addr, sizeof(addr)) < 0) {
        Logger::error("Failed to bind");
        close(server_fd_);
        return false;
    }

    if (listen(server_fd_, 5) < 0) {
        Logger::error("Failed to listen");
        close(server_fd_);
        return false;
    }

    running_ = true;
    Logger::info("Server started on port " + std::to_string(port));
    return true;
}

void Server::run() {
    int nextId = 1;

    while (running_) {
        int client_fd = accept(server_fd_, nullptr, nullptr);
        if (client_fd < 0) {
            Logger::error("Failed to accept client");
            continue;
        }

        Logger::info("New client connected, fd=" + std::to_string(client_fd));

        auto handler = std::make_shared<ClientHandler>(client_fd, nextId++, this);

        {
            std::lock_guard<std::mutex> lock(clients_mutex_);
            clients_.push_back(handler);
        }

        std::thread t(&ClientHandler::run, handler);
        t.detach();
    }
}

void Server::broadcast(const std::string &msg, int senderId) {
    std::lock_guard<std::mutex> lock(clients_mutex_);

    Logger::info("Broadcasting message from " + std::to_string(senderId));

    for (auto &client : clients_) {
        if (client->getId() == senderId) continue;
        client->sendMessage("Client " + std::to_string(senderId) + ": " + msg);
    }
} 

void Server::removeClient(int clientId) {
    std::lock_guard<std::mutex> lock(clients_mutex_);

    clients_.erase(
        std::remove_if(
            clients_.begin(),
            clients_.end(),
            [clientId](const std::shared_ptr<ClientHandler> &c) {
                return c->getId() == clientId;
            }
        ),
        clients_.end()
    );

    Logger::info("Client " + std::to_string(clientId) + " removed");
}
