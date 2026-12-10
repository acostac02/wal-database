#include <filesystem>
#include <iostream>

#include "test/test.h"
#include "server/TcpServer.h"
#include "client/TcpClient.h"
#include <thread>

int main() {
    TcpServer server(
        8080,
        1024ULL * 1024 * 1024,
        1024 * 1024
    );

    std::thread serverThread([&server]() {
        server.run();
    });

    serverThread.detach();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(200)
    );

    try {
        TcpClient client("127.0.0.1", 8080);

        auto resp = client.createUser(
            "aris",
            "password123"
        );

        std::cout
            << "success=" << resp.success
            << " payload=" << resp.payload
            << '\n';
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << '\n';
    }
}
