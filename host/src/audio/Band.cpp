#include "Band.hpp"

#include <algorithm>
#include <cmath>

namespace audioled::audio {
    Band::Band(FrequencyRange range)
        : range(range), minFloor(0.05f) {
    }

    void Band::Update(std::span<const float> mags, std::uint32_t sampleRate, std::uint32_t sampleSize) {
        float sum = 0.f;
        float count = 0.f;
        for (size_t k = 0; k < mags.size(); ++k) {
            float hz = k * sampleRate / static_cast<float>(sampleSize);
            if (InRange(hz)) {
                sum += mags[k] * mags[k];
                count++;
            }
        }
        value = std::sqrt(sum / count);
    }

    float Band::Value() const {
        return value;
    }

    bool Band::InRange(float hz) const {
        return hz >= range.from && hz < range.to;
    }
}
