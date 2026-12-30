#pragma once
#include <functional>
#include <string>
#include <cstdint>

#include "../miniaudio.h"
#include "IAudioCapture.hpp"

namespace audioled::audio {

    enum class AudioFormat {
        f32
    };

    class MiniAudioCapture : public IAudioCapture {
    public:
        MiniAudioCapture(const std::string& deviceId, std::uint32_t sampleRate, AudioFormat format);
        ~MiniAudioCapture() override;
        void Start(AudioCallback callback) override;
        void Stop() override;
        [[nodiscard]] std::uint32_t SampleRate() const override;
    private:
        ma_device device{};
        ma_context context{};
        std::uint32_t sampleRate{};
        AudioCallback callback;

        static ma_format TranslateFormat(AudioFormat format);
        static void InternalCallback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);
    };
}
