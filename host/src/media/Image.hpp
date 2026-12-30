#pragma once
#include <cstdint>
#include <vector>

namespace audioled::media {
    class Image {
    public:
        ~Image();
        static Image FromBytes(const std::vector<std::byte>& data);
        [[nodiscard]] std::uint32_t Width() const;
        [[nodiscard]] std::uint32_t Height() const;
        [[nodiscard]] const std::uint8_t* Data() const;
    private:
        explicit Image(const std::vector<std::byte> &data);

        std::uint8_t* imageData{};
        std::int32_t width{}, height{};
    };
}
