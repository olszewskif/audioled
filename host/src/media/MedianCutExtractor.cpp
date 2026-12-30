#include "MedianCutExtractor.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>

#include "Image.hpp"

namespace audioled::media {
    std::vector<color::RGB> MedianCutExtractor::ExtractColors(const Image& image, std::uint8_t colorCount) {
        std::vector<color::RGB> pixels = ConvertToRGB(image);
        int depth = static_cast<int>(std::ceil(std::log2(colorCount)));

        std::vector<color::RGB> colors = MedianCut(pixels, depth);

        std::cout << "FINAL COLORS:\n";
        for (auto& c : colors) {
            std::cout << "\033[48;2;" << (int)c.R() << ";" << (int)c.G() << ";" << (int)c.B() << "m      \033[0m\n";
        }
        return colors;
    }

    std::vector<color::RGB> MedianCutExtractor::MedianCut(std::vector<color::RGB>& pixels, std::uint8_t depth) {
        if (pixels.empty()) {
            return {};
        }

        if (depth == 0 || pixels.size() <= 1) {
            color::RGB avg{};
            for (int i = 0; i < color::RGB::CHANNELS; ++i) {
                std::uint32_t sum{};
                for (const auto& e : pixels) {
                    sum += e[i];
                }
                avg[i] = sum / pixels.size();
            }
            return { avg };
        }

        color::RGB maxes = color::RGB::Black();
        color::RGB mins = color::RGB::White();
        std::uint8_t maxRange{};
        std::uint8_t maxRangeIdx{};

        for (const auto& e : pixels) {
            for (size_t i = 0; i < color::RGB::CHANNELS; ++i) {
                if (e[i] > maxes[i]) {
                    maxes[i] = e[i];
                }
                if (e[i] < mins[i]) {
                    mins[i] = e[i];
                }
            }
        }

        for (size_t i = 0; i < color::RGB::CHANNELS; ++i) {
            if (maxes[i] - mins[i] > maxRange) {
                maxRange = maxes[i] - mins[i];
                maxRangeIdx = i;
            }
        }

        auto median = pixels.begin() + pixels.size() / 2;
        std::nth_element(pixels.begin(), median, pixels.end(), [maxRangeIdx](const color::RGB& a, const color::RGB& b) {
            return a[maxRangeIdx] > b[maxRangeIdx];
        });

        std::vector lower(pixels.begin(), median);
        std::vector upper(median, pixels.end());

        std::vector resLower = MedianCut(lower, depth - 1);
        std::vector resUpper = MedianCut(upper, depth - 1);
        std::vector res = resLower;
        res.insert(res.end(), resUpper.begin(), resUpper.end());

        return res;
    }

    std::vector<color::RGB> MedianCutExtractor::ConvertToRGB(const Image& image) {
        std::uint32_t width = image.Width();
        std::uint32_t height = image.Height();
        const std::uint8_t* imageData = image.Data();

        std::uint32_t targetWidth = std::min(width, 64u);
        std::uint32_t targetHeight = std::min(height, 64u);
        int strideX = width / targetWidth;
        int strideY = height / targetHeight;

        std::vector<color::RGB> pixels{};

        for (size_t y = 0; y < height; y += strideY) {
            for (size_t x = 0; x < width; x += strideX) {
                std::uint8_t r = imageData[(y * width + x) * color::RGB::CHANNELS];
                std::uint8_t g = imageData[(y * width + x) * color::RGB::CHANNELS + 1];
                std::uint8_t b = imageData[(y * width + x) * color::RGB::CHANNELS + 2];
                pixels.emplace_back(color::RGB{{r, g, b}});
            }
        }

        return pixels;
    }
}
