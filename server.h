#ifndef SERVER_H
#define SERVER_H

#include <vector>
#include <memory>
#include <mutex>
#include <string>

class ClientHandler;

class Server {
public:
    Server();
    ~Server();

    bool start(int port);
    void run(); // accept loop

    void broadcast(const std::string &msg, int senderId);
    void removeClient(int clientId);

private:
    int server_fd_;
    std::vector<std::shared_ptr<ClientHandler>> clients_;
    std::mutex clients_mutex_;
    bool running_;
};

#endif
