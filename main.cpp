#include <filesystem>
#include <iostream>

#include "test/test.h"
#include "server/TcpServer.h"

int main() {
    TcpServer server(
        8080,
        1024ULL * 1024 * 1024,
        1024 * 1024
    );

    server.run();
}
