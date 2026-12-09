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

    Response createUser(std::string &username, std::string &password);

    Response login(std::string &username, std::string &password);

    Response put(std::string &key, std::string &value);

    Response get(std::string &key);

    Response has(std::string &key);

    Response remove(std::string &key);

    Response deleteUser();

    private:
    SocketHandle socket_ = INVALID_SOCKET_HANDLE;

    Response readResponse();

};

#endif //KWDB_TCPCLIENT_H