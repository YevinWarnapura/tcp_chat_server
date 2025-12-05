#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include <string>

class Server;

class ClientHandler {
public:
    ClientHandler(int socket_fd, int id, Server *server);
    void run(); 
    int getId() const { return id_; }

    void sendMessage(const std::string &msg);

private:
    int socket_fd_;
    int id_;
    Server *server_;
};

#endif
