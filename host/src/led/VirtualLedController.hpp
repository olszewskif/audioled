#pragma once
#include <string_view>

#include "ILedController.hpp"
#include "../network/HttpServer.hpp"

namespace audioled::led {
    class VirtualLedController : public ILedController {
    public:
        explicit VirtualLedController(net::HttpServer& server);
        void Send(const Data &data) override;
    private:
        net::HttpServer& server;

        AudioData audio{};
        ColorData color{};
        ConfigData config{};
    };
}
