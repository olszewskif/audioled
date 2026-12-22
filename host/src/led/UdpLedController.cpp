#include "UdpLedController.hpp"

#include <algorithm>

namespace audioled::led {
    UdpLedController::UdpLedController(std::string_view ip, std::uint16_t port)
        : client(ip, port) {
    }

    void UdpLedController::Send(const Data &data) {
        std::span<const std::byte> bytes{};

        if (std::holds_alternative<AudioData>(data)) {
            auto d = get<AudioData>(data);
            protocol::AudioPacket packet {
                .type = protocol::PacketType::AudioPacket,
                .bandCount = d.bandCount,
                .loudness = d.loudness
            };
            std::ranges::copy_n(d.bands, d.bandCount, packet.bands);
            bytes = std::as_bytes(std::span{&d, 1});
        }
        if (std::holds_alternative<ColorData>(data)) {
            auto d = get<ColorData>(data);
            protocol::ColorPacket packet {
                .type = protocol::PacketType::ColorPacket,
                .colorCount = d.colorCount
            };
            std::ranges::copy_n(d.colors, d.colorCount, packet.colors);
            bytes = std::as_bytes(std::span{&d, 1});
        }
        if (std::holds_alternative<ConfigData>(data)) {
            auto d = get<ConfigData>(data);
            protocol::ConfigPacket packet {
                .type = protocol::PacketType::ConfigPacket,
                .intensity = d.intensity
            };
            bytes = std::as_bytes(std::span{&d, 1});
        }

        client.Send(bytes);
    }
}
