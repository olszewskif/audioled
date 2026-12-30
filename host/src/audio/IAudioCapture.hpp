#pragma once
#include <functional>
#include <span>

namespace audioled::audio {

    using AudioCallback = std::function<void(std::span<const float> samples)>;

    class IAudioCapture {
    public:
        virtual ~IAudioCapture() = default;
        virtual void Start(AudioCallback callback) = 0;
        virtual void Stop() = 0;
        [[nodiscard]] virtual std::uint32_t SampleRate() const = 0;
    };
}