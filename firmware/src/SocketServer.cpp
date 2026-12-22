#include "SocketServer.hpp"

#include <WiFi.h>

namespace audioled {

    void SocketServer::Start(std::uint32_t port) {
        udp.begin(port);
        Serial.printf("Listening on %s:%lu\n", WiFi.localIP().toString().c_str(), port);
    }

    std::uint32_t SocketServer::Receive(std::span<std::byte> buffer) {
        int packetSize = udp.parsePacket();
        if (packetSize <= 0) return 0;

        return udp.read(reinterpret_cast<unsigned char*>(buffer.data()), buffer.size());
    }
}
