#pragma once
#include <memory>

#include "Band.hpp"
#include "IAudioCapture.hpp"
#include "../led/LedManager.hpp"

namespace audioled::audio {
    class AudioManager {
    public:
        AudioManager(std::unique_ptr<IAudioCapture> audioCapture, led::LedManager& ledManager, std::uint32_t sampleSize = 1024);
    private:
        std::unique_ptr<IAudioCapture> capture{};
        led::LedManager& manager;
        std::uint32_t sampleSize{};
        std::vector<float> buffer{};
        std::vector<float> outputBuffer{};
        std::vector<Band> bands{};

        void ProcessSamples(std::span<const float> samples);
        void ProcessSamples();
        void UpdateBands();
    };
}
