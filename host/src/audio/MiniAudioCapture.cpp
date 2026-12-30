#include "MiniAudioCapture.hpp"

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace audioled::audio {
    MiniAudioCapture::MiniAudioCapture(const std::string& deviceId, std::uint32_t sampleRate, AudioFormat format)
        : sampleRate(sampleRate) {
        ma_context_init(nullptr, 0, nullptr, &context);
        ma_device_config deviceConfig = ma_device_config_init(ma_device_type_capture);
        ma_device_id id{};
        deviceId.copy(id.pulse, sizeof(id.pulse) - 1);

        deviceConfig.capture.pDeviceID = &id;
        deviceConfig.capture.format    = TranslateFormat(format);
        deviceConfig.capture.channels  = 1;
        deviceConfig.sampleRate        = sampleRate;
        deviceConfig.pUserData         = this;
        deviceConfig.dataCallback      = InternalCallback;

        ma_result res = ma_device_init(&context, &deviceConfig, &device);
        if (res != MA_SUCCESS) {
            throw std::runtime_error("Failed to initialize device!");
        }
    }

    MiniAudioCapture::~MiniAudioCapture() {
        MiniAudioCapture::Stop();
        ma_device_uninit(&device);
        ma_context_uninit(&context);
    }

    void MiniAudioCapture::Start(AudioCallback callback) {
        this->callback = std::move(callback);
        ma_result res = ma_device_start(&device);
        if (res != MA_SUCCESS) {
            throw std::runtime_error("Failed to start device!");
        }
    }

    void MiniAudioCapture::Stop() {
        ma_device_stop(&device);
    }

    std::uint32_t MiniAudioCapture::SampleRate() const {
        return sampleRate;
    }

    ma_format MiniAudioCapture::TranslateFormat(AudioFormat format) {
        switch (format) {
            case AudioFormat::f32:
                return ma_format_f32;
            default:
                return ma_format_unknown;
        }
    }

    void MiniAudioCapture::InternalCallback(ma_device *pDevice, void *pOutput, const void *pInput, ma_uint32 frameCount) {
        std::span samples{static_cast<const float*>(pInput), frameCount * pDevice->capture.channels};
        static_cast<MiniAudioCapture*>(pDevice->pUserData)->callback(samples);
    }
}
