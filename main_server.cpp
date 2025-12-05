#include "server.h"

int main() {
    Server server;

    if (!server.start(6000)) {
        return 1;
    }

    server.run();

    return 0;
}
