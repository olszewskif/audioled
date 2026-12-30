#pragma once
#include <cstdint>
#include <span>

namespace audioled::audio {

    struct FrequencyRange {
        float from{};
        float to{};
    };

    class Band {
    public:
        explicit Band(FrequencyRange range);
        void Update(std::span<const float> mags, std::uint32_t sampleRate, std::uint32_t sampleSize);
        [[nodiscard]] float Value() const;
    private:
        FrequencyRange range{};
        float value{};
        float runningMax{};
        float minFloor{};

        [[nodiscard]] bool InRange(float hz) const;
    };
}
