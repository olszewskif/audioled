#include "AudioManager.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

#include "../Algorithms.hpp"

namespace audioled::audio {
    AudioManager::AudioManager(std::unique_ptr<IAudioCapture> audioCapture, led::LedManager &ledManager, std::uint32_t sampleSize)
        : capture(std::move(audioCapture)), manager(ledManager), sampleSize(sampleSize) {
        buffer.reserve(sampleSize);
        outputBuffer.resize(sampleSize / 2 + 1);
        bands = {
            Band{{.from = 40.f,     .to = 130.f}},
            Band{{.from = 130.f,    .to = 350.f}},
            Band{{.from = 350.f,    .to = 1200.f}},
            Band{{.from = 1200.f,   .to = 4000.f}},
            Band{{.from = 4000.f,   .to = 14000.f}}
        };

        if (capture) {
            capture->Start([this](std::span<const float> samples) {
                ProcessSamples(samples);
            });
        }
    }

    void AudioManager::ProcessSamples(std::span<const float> samples) {
        for (const auto& e : samples) {
            if (buffer.size() == sampleSize) {
                ProcessSamples();
                buffer.clear();
            }
            buffer.push_back(e);
        }
    }

    void AudioManager::ProcessSamples() {
        float loudness = algorithms::QuadraticMean(buffer);
        algorithms::FastFourierTransform(buffer, outputBuffer);
        UpdateBands();

        AudioData data {.bandCount = static_cast<std::uint8_t>(bands.size()), .loudness = loudness};
        std::ranges::transform(bands, data.bands, [](const Band& b) {
            return b.Value();
        });

        manager.Send(data);
    }

    void AudioManager::UpdateBands() {
        for (auto& band : bands) {
            band.Update(outputBuffer, capture->SampleRate(), sampleSize);
            // std::cout << "Band: " << band.Value() << "\n";
        }
        // std::cout << "\n";
    }
}
