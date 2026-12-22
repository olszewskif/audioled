#pragma once
#include "network/UdpSocketClient.hpp"

namespace audioled {

    struct Config {
        float intensity{1.f};
    };

    class ConfigService {
    public:
        ConfigService(SocketClient& socketClient);
        void UpdateConfig(const Config& config);
    private:
        SocketClient& socketClient;
    };
}
