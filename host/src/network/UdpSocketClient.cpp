#include "UdpSocketClient.hpp"

#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>

namespace audioled::net {
    UdpSocketClient::UdpSocketClient(std::string_view serverIp, std::uint32_t serverPort) {
        if ((fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
            std::cerr << "Failed to create a socket!";
            return;
        }

        serverAddress.sin_family = AF_INET;
        serverAddress.sin_addr.s_addr = inet_addr(serverIp.data());
        serverAddress.sin_port = htons(serverPort);

        if (int status; (status = connect(fd, reinterpret_cast<sockaddr*>(&serverAddress), sizeof(serverAddress))) < 0) {
            std::cerr << "Failed to connect!";
            return;
        }
    }

    UdpSocketClient::~UdpSocketClient() {
        close(fd);
    }

    void UdpSocketClient::Send(std::span<const std::byte> bytes) const {
        send(fd, bytes.data(), bytes.size(), 0);
    }
}
