#ifndef KWDB_TCPCLIENT_H
#define KWDB_TCPCLIENT_H

#include "../common/SocketDefs.h"
#include "Response.h"
#include "Request.h"

#include <cstdint>

struct serverConnection {
    SocketHandle socket;
    sockaddr_in address;
};

class TcpClient {
    public:
    int connectToServer(const std::string& serverAddress, uint16_t port);
    Response sendRequest(const Request& req, const serverConnection& serverConn);

    void checkConnection() const;
    void disconnect();

    private:
    SocketHandle socket_ = INVALID_SOCKET_HANDLE;

}

#endif //KWDB_TCPCLIENT_H