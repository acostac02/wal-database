#ifndef PROTOCOL_UTILS_H
#define PROTOCOL_UTILS_H

#include "SocketDefs.h"
#include <stdexcept>
#include <winsock2.h>

    void readExact(
        const SocketHandle sock,
        char *buffer,
        const size_t size
    );

    void sendExact(
        const SocketHandle sock,
        const char *data,
        const size_t size
    );

#endif
