#include "client_handler.h"
#include "server.h"
#include "logger.h"
#include "protocol.h"

#include <unistd.h>
#include <cstring>

ClientHandler::ClientHandler(int socket_fd, int id, Server *server)
    : socket_fd_(socket_fd), id_(id), server_(server) {}

void ClientHandler::run() {
    Logger::info("Client handler started for id=" + std::to_string(id_));

    char buffer[1024];

    while (true) {
        std::memset(buffer, 0, sizeof(buffer));
        int bytes = read(socket_fd_, buffer, sizeof(buffer));
        if (bytes <= 0) {
            Logger::info("Client " + std::to_string(id_) + " disconnected");
            break;
        }

        std::string raw(buffer, bytes);
        std::string decoded = Protocol::decode(raw);

        Logger::info("Received from client " + std::to_string(id_) + ": " + decoded);

        server_->broadcast(decoded, id_);
    }

    close(socket_fd_);
    server_->removeClient(id_);
}

void ClientHandler::sendMessage(const std::string &msg) {
    std::string encoded = Protocol::encode(msg);
    ssize_t sent = write(socket_fd_, encoded.c_str(), encoded.size());
    if (sent < 0) {
        Logger::error("Failed to send message to client " + std::to_string(id_));
    }
}
