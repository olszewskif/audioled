#pragma once
#include <cstdint>
#include <functional>
#include <span>
#include <string>

#include "miniaudio.h"

namespace audioled {

    using Callback = std::function<void(std::span<const float> samples)>;

    enum class AudioFormat {
        f32
    };

    class AudioCapture {
    public:
        AudioCapture(const std::string& deviceId, std::uint32_t sampleRate, AudioFormat format);
        ~AudioCapture();
        void Start(const Callback& cb);
        void Stop();

        [[nodiscard]] std::uint32_t SampleRate() const;
    private:
        ma_device device{};
        ma_context context{};
        Callback callback;
        std::uint32_t sampleRate{};

        static ma_format TranslateFormat(AudioFormat format);
        static void InternalCallback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);
    };
}
