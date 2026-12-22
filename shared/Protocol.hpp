#pragma once
#include <cstdint>

#include "Color.hpp"

namespace audioled::protocol {

    enum class PacketType : std::uint8_t {
        AudioPacket     = 0,
        ColorPacket     = 1,
        ConfigPacket    = 2
    };

    struct __attribute__((packed)) AudioPacket {
        constexpr static std::uint8_t MAX_BANDS = 5;
        PacketType type{PacketType::AudioPacket};
        std::uint8_t bandCount{};
        float bands[MAX_BANDS]{};
        float loudness{};
    };

    struct __attribute__((packed)) ColorPacket {
        constexpr static std::uint8_t MAX_COLORS = 8;
        PacketType type{PacketType::ColorPacket};
        std::uint8_t colorCount{};
        color::RGB colors[MAX_COLORS]{};
    };

    struct __attribute__((packed)) ConfigPacket {
        PacketType type{PacketType::ConfigPacket};
        float intensity{};
    };
}
