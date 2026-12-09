//
// Created by arisu on 09/12/2026.
//

#include "protocolUtils.h"

#include <stdexcept>
#include <winsock2.h>

    /**
     * @brief Reads an exact number of bytes from a socket.
     *
     * Repeatedly calls recv() until the requested number of bytes has been received. This function is
     * required because a single recv() call may return fewer bytes than requested even when additional
     * data is available.
     *
     * @param sock Source socket.
     * @param buffer Destination buffer.
     * @param size Number of bytes to read.
     *
     * @throws std::runtime_error If the connection is closed or a receive error occurs before all bytes
     *                            are read.
     */
    void readExact(
        const SocketHandle sock,
        char *buffer,
        const size_t size
    ) {
        size_t total = 0;
        while (total < size) {
            int received = recv(
                sock,
                buffer + total,
                static_cast<int>(size - total),
                0
            );

            if (received == 0)
                throw std::runtime_error("connection closed by peer");
            if (received < 0)
                throw std::runtime_error("receive failed or timed out (WSA error " +
                                        std::to_string(WSAGetLastError()) + ")");
                        total += received;
                    }
    }

    /**
     * @brief Sends an exact number of bytes through a socket.
     *
     * Repeatedly calls send() until the entire buffer has been transmitted. This function is required
     * because a single send() call may transfer only part of the provided data.
     *
     * @param sock Destination socket.
     * @param data Buffer containing the bytes to send.
     * @param size Number of bytes to transmit.
     *
     * @throws std::runtime_error If the connection is closed or a transmission error occurs before all
     *                            bytes are sent.
     */
    void sendExact(
        const SocketHandle sock,
        const char *data,
        const size_t size
    ) {
        size_t total = 0;

        while (total < size) {
            int sent = send(
                sock,
                data + total,
                static_cast<int>(size - total),
                0
            );

            if (sent == SOCKET_ERROR) {
                throw std::runtime_error("Failed to send data");
            }

            total += sent;
        }
    }
