#ifndef KWDB_TCPCLIENT_H
#define KWDB_TCPCLIENT_H

#include "../common/protocol/SocketDefs.h"
#include "../common/protocol/Request.h"
#include "../common/protocol/Response.h"

#include <cstdint>

struct serverConnection {
    SocketHandle socket;
    sockaddr_in address;
};

class TcpClient {
    public:

    TcpClient(const std::string& serverAddress, uint16_t port);

    int connectToServer(const std::string& serverAddress, uint16_t port);
    Response sendRequest(const Request& req);

    void checkConnection();
    void disconnect();

    Response createUser(const std::string &username, const std::string &password);

    Response login(const std::string &username, const std::string &password);

    Response put(const std::string &key, const std::string &value);

    Response get(const std::string &key);

    Response has(const std::string &key);

    Response remove(const std::string &key);

    Response deleteUser();

    private:
    SocketHandle socket_ = INVALID_SOCKET_HANDLE;

    Response readResponse();
    Response packAndSend(const Command &cmd, const std::vector<std::string> &args);

};

#endif //KWDB_TCPCLIENT_H