#include <iostream>
#include <thread>
#include <string>
#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

void receiveLoop(int sock) {
    char buffer[1024];
    while (true) {
        std::memset(buffer, 0, sizeof(buffer));
        int bytes = read(sock, buffer, sizeof(buffer));
        if (bytes <= 0) {
            std::cout << "Disconnected from server.\n";
            break;
        }
        std::string msg(buffer, bytes);
        std::cout << "[SERVER] " << msg << std::endl;
    }
}

int main() {
    std::string serverIp = "127.0.0.1";
    int port = 6000;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cerr << "Failed to create socket\n";
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, serverIp.c_str(), &addr.sin_addr);

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "Failed to connect to server\n";
        close(sock);
        return 1;
    }

    std::cout << "Connected to server. Type messages and press Enter.\n";

    std::thread t(receiveLoop, sock);
    t.detach();

    std::string line;
    while (true) {
        std::getline(std::cin, line);
        if (line == "/quit") {
            break;
        }
        if (!line.empty()) {
            write(sock, line.c_str(), line.size());
        }
    }

    close(sock);
    std::cout << "Client exiting.\n";
    return 0;
}
