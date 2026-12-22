#pragma once
#include <complex>
#include <memory>
#include <mutex>
#include <Protocol.hpp>

#include "network/ApiController.hpp"
#include "AudioCapture.hpp"
#include "Band.hpp"
#include "ColorExtractor.hpp"
#include "Context.hpp"
#include "network/HttpClient.hpp"
#include "IMediaMonitor.hpp"
#include "network/UdpSocketClient.hpp"
#include "network/HttpServer.hpp"

namespace audioled {
    class Application {
    public:
        Application();
    private:
        constexpr static std::uint8_t COLOR_COUNT = 4;
        bool running{};
        AudioCapture audio;
        SocketClient client;
        std::vector<float> dataBuffer{};
        std::vector<float> magsBuffer{};
        std::uint32_t sampleSize{};
        std::vector<Band> bands{};
        std::unique_ptr<IMediaMonitor> monitor;
        HttpClient http{};
        ColorExtractor color{};
        protocol::ColorPacket currentColors{};
        std::mutex colorMutex{};
        HttpServer httpServer{};
        ConfigService configService;
        ApiContext apiContext;
        ApiController apiController;

        void Run();

        void HandleAudioCallback(std::span<const float> samples);
        void HandleMonitorCallback(std::string_view url);
        void ProcessSamples();
        void SendColors();
        [[nodiscard]] static float CalculateLoudness(std::span<const float> samples);

        static void DiscreteFourierTransform(std::span<const float> samples, std::span<float> output);
        static void ComputeFFT(std::span<const float> samples, std::span<float> output);
        static std::vector<std::complex<float>> FastFourierTransform(std::span<const float> samples);
        void UpdateBands();
    };
}
