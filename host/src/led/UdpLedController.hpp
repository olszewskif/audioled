#pragma once
#include "ILedController.hpp"
#include "../network/UdpSocketClient.hpp"

namespace audioled::led {
    class UdpLedController : public ILedController {
    public:
        UdpLedController(std::string_view ip, std::uint16_t port);
        void Send(const Data &data) override;
    private:
        net::UdpSocketClient client;
    };
}
