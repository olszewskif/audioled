#pragma once
#include <cstdint>
#include <span>
#include <string_view>
#include <netinet/in.h>

namespace audioled::net {
    class UdpSocketClient {
    public:
        UdpSocketClient(std::string_view serverIp, std::uint32_t serverPort);
        ~UdpSocketClient();
        void Send(std::span<const std::byte> bytes) const;
    private:
        std::int32_t fd{-1};
        sockaddr_in serverAddress{};
    };
}
