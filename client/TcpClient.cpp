#include "TcpClient.h"

#include <iostream>
#include <cstdint>
#include <sstream>
#include <stdexcept>

#include "../common/format.h"
#include "../common/protocol/Request.h"
#include "../common/protocol/protocolUtils.h"

TcpClient::TcpClient(const std::string &serverAddress, uint16_t port) {
    connectToServer(serverAddress, port);
}


/**
 * @brief Connects to a server at the specified address and port.
 * @param serverAddress The address of the server to connect to.
 * @param port The port of the server to connect to.
 * @return 0 on success, -1 on failure.
 */
int TcpClient::connectToServer(const std::string &serverAddress, uint16_t port) {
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
    if (connect(socket_, reinterpret_cast<sockaddr *>(&serverAddr), sizeof(serverAddr)) < 0) {
        closeSocket(socket_);
        return -1;
    }

    return 0;
}

/**
 * @brief catch the response from the server.
 *
 * Reads the request success (true / false) and the payload, extract the string from the payload by calling
 * the function readString().
 *
 * @return the response sent by the server
 */
Response TcpClient::readResponse() {
    Response r{};

    uint8_t success;
    readExact(socket_, reinterpret_cast<char *>(&success), sizeof(success));

    uint32_t payloadSize;
    readExact(socket_, reinterpret_cast<char *>(&payloadSize), sizeof(payloadSize));

    std::string payload(payloadSize, '\0');
    readExact(socket_, payload.data(), payloadSize);

    r.success = success;

    std::istringstream in(payload);
    r.payload = format::readString(in);

    return r;
}

/**
 * @brief Send the client request to the server.
 *
 * Serializes request command and related payload, send the request to the server by using the function sendExact().
 *
 * @param req the request to send
 * @return the server response
 */
Response TcpClient::sendRequest(const Request &req) {
    Response r{};

    std::ostringstream payload(std::ios::binary);

    for (const auto &arg: req.args) {
        format::writeString(payload, arg);
    }

    std::string payloadData = payload.str();

    uint8_t command = static_cast<uint8_t>(req.command);
    uint32_t payloadSize = static_cast<uint32_t>(payloadData.size());

    sendExact(socket_, reinterpret_cast<const char *>(&command), sizeof(command));
    sendExact(socket_, reinterpret_cast<const char *>(&payloadSize), sizeof(payloadSize));
    sendExact(socket_,payloadData.data(),payloadData.size());

    return readResponse();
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
 *
 * Send a ping request and return true if the server replay with positive success and "PONG" as payload.
 *
 * @throw std::runtime_error if the socket is not connected.
 * @return the check success
 */
void TcpClient::checkConnection() {
    if (socket_ == INVALID_SOCKET_HANDLE) {
        throw std::runtime_error("Socket is not connected");
    }

    Request req{
        Command::Ping,
        {}
    };

    try {
        auto resp = sendRequest(req);

        std::cout << "[CLIENT] success="
                << resp.success
                << " payload="
                << resp.payload
                << '\n';
    } catch (const std::exception &e) {
        std::cerr << "[CLIENT] "
                << e.what()
                << '\n';
    }
}

/**
 * @brief Support function, used to avoid code duplication in the client request methods.
 * Create and send the request with the desired command and arguments.
 *
 * @param cmd the requested command
 * @param args parameters
 * @return the server response
 */
Response TcpClient::packAndSend(const Command &cmd, const std::vector<std::string> &args) {
    Request r{
        cmd,
        args
    };

    return sendRequest(r);
}

Response TcpClient::createUser(
    const std::string &username,
    const std::string &password) {
    return packAndSend(
        Command::CreateUser,
        {username, password}
    );
}

Response TcpClient::deleteUser() {
    return packAndSend(
        Command::DeleteUser,
        {}
    );
}

Response TcpClient::login(
    const std::string &username,
    const std::string &password) {
    return packAndSend(
        Command::Login,
        {username, password}
    );
}

Response TcpClient::put(
    const std::string &key,
    const std::string &value) {
    return packAndSend(
        Command::Put,
        {key, value}
    );
}

Response TcpClient::get(
    const std::string &key) {
    return packAndSend(
        Command::Get,
        {key}
    );
}

Response TcpClient::has(
    const std::string &key) {
    return packAndSend(
        Command::Has,
        {key}
    );
}

Response TcpClient::remove(
    const std::string &key) {
    return packAndSend(
        Command::Remove,
        {key}
    );
}
