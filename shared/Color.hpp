#pragma once
#include <array>
#include <cstdint>

namespace audioled::color {

    struct RGB {
        static constexpr std::uint8_t CHANNELS = 3;
        std::array<std::uint8_t, CHANNELS> data{};

        constexpr static RGB White() {
            return {255, 255, 255};
        }

        constexpr static RGB Black() {
            return {0, 0, 0};
        }

        [[nodiscard]] std::uint8_t R() const {
            return data[0];
        }

        [[nodiscard]] std::uint8_t G() const {
            return data[1];
        }

        [[nodiscard]] std::uint8_t B() const {
            return data[2];
        }

        std::uint8_t& operator[](std::size_t i) {
            return data[i];
        }

        std::uint8_t operator[](std::size_t i) const {
            return data[i];
        }
    };
    static_assert(sizeof(RGB) == 3);
    static_assert(std::is_trivially_copyable_v<RGB>);
}
