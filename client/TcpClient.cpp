#include "TcpClient.h"
#include "format.h"
#include <sstream>
#include "server/Request.h"
#include <stdexcept>

/**
 * @brief Connects to a server at the specified address and port.
 * @param serverAddress The address of the server to connect to.
 * @param port The port of the server to connect to.
 * @return 0 on success, -1 on failure.
 */
int TcpClient::connectToServer(const std::string& serverAddress, uint16_t port) {
    socket_ = socket(
        AF_INET, //ipv4
        SOCK_STREAM, //connection-oriented socket
        0 //predefined protocol for the given socket type (TCP)
        );
    
    if (socket_ == INVALID_SOCKET_HANDLE) {
        return -1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port); 

    // Convert string ip address to binary form
    if (inet_pton(AF_INET, serverAddress.c_str(), &serverAddr.sin_addr) <= 0) {
        return -1;
    }

    // Connect to the server
    if (connect(socket_, reinterpret_cast<sockaddr*>(&serverAddr) , sizeof(serverAddr)) < 0) {
        closeSocket(socket_);
        return -1;
    }

    return 0;
}

Response TcpClient::sendRequest(const Request& req, const serverConnection& serverConn) {

    std::ostringstream payload(std::ios::binary);
    format::writeString(payload, req.args);
    

}

/**
 * @brief Disconnects from the server and closes the socket.
 * First checks if the socket is valid, then closes it and set the socket handle to INVALID_SOCKET_HANDLE.
 */
void TcpClient::disconnect() {
    if (socket_ != INVALID_SOCKET_HANDLE) {
        closeSocket(socket_);
        socket_ = INVALID_SOCKET_HANDLE;
    }
}

/**
 * @brief Checks if the client is connected to the server.
 * @throw std::runtime_error if the socket is not connected.
 */
void TcpClient::checkConnection() const {
    if (socket_ == INVALID_SOCKET_HANDLE) {
        throw std::runtime_error("Socket is not connected");
    }

    Request req {};
    req.command = Command::Ping;

    Response pingResp = sendRequest(req);
}