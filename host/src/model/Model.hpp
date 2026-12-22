#pragma once
#include <Color.hpp>
#include <cstdint>

namespace audioled {

    struct AudioData {
        constexpr static std::uint8_t MAX_BANDS = 5;

        std::uint8_t bandCount{};
        float bands[MAX_BANDS]{};
        float loudness{};
    };

    struct ColorData {
        constexpr static std::uint8_t MAX_COLORS = 8;

        std::uint8_t colorCount{};
        color::RGB colors[MAX_COLORS]{};
    };

    struct ConfigData {
        float intensity{};
    };

}
