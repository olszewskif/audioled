#include "ConfigService.hpp"

#include <Protocol.hpp>

namespace audioled {
    ConfigService::ConfigService(SocketClient &socketClient)
        : socketClient(socketClient) {
    }

    void ConfigService::UpdateConfig(const Config &config) {
        protocol::ConfigPacket message{.intensity = config.intensity};
        socketClient.Send(std::as_bytes(std::span{&message, 1}));
    }
}
