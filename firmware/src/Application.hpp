#pragma once
#include "ILedController.hpp"
#include "SocketServer.hpp"
#include "../shared/Protocol.hpp"
#include <memory>

namespace audioled {

    class Application {
    public:
        Application() = default;
        void Init();
        void Update();
    private:
        constexpr static size_t MAX_PACKET_SIZE = std::max(sizeof(protocol::AudioPacket), sizeof(protocol::ColorPacket));
        std::array<std::byte, MAX_PACKET_SIZE> buffer{};
        SocketServer server{};
        std::unique_ptr<ILedController> leds{};

        void HandleIncomingPackets();
    };
}
