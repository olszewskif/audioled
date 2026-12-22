#pragma once
#include <array>
#include <cstdint>
#include <iostream>
#include <vector>

#include "Image.hpp"
#include "../shared/Color.hpp"

namespace audioled {


    class ColorExtractor {
    public:
        std::vector<color::RGB> ExtractColors(const Image& image, std::uint8_t colorCount);
    private:
        static std::vector<color::RGB> MedianCut(std::vector<color::RGB>& pixels, std::uint8_t depth);
        static std::vector<color::RGB> ConvertToRGB(const Image& image);
    };
}
