#pragma once
#include <Color.hpp>
#include <vector>

#include "Image.hpp"

namespace audioled::media {
    class IColorExtractor {
    public:
        virtual ~IColorExtractor() = default;
        virtual std::vector<color::RGB> ExtractColors(const Image& image, std::uint8_t colorCount) = 0;
    };
}
