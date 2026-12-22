#pragma once
#include <span>
#include <cstdint>
#include <WiFiUdp.h>

namespace audioled {
    class SocketServer {
    public:
        SocketServer() = default;
        void Start(std::uint32_t port);
        std::uint32_t Receive(std::span<std::byte> buffer);
    private:
        WiFiUDP udp{};
    };
}
