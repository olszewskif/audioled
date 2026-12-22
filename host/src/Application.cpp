#include "Application.hpp"

#include <algorithm>
#include <cmath>

#include "DesktopSpotifyMonitor.hpp"
#include "Image.hpp"
#include "../shared/Protocol.hpp"

namespace audioled {
    Application::Application()
        : audio("alsa_output.pci-0000_01_00.1.hdmi-stereo.monitor", 44100, AudioFormat::f32),
          client("192.168.1.224", 8080),
          sampleSize(1024),
          configService(client),
          apiContext(httpServer, configService),
          apiController(apiContext) {

        dataBuffer.reserve(sampleSize);
        magsBuffer.resize(sampleSize / 2 + 1);
        bands = {
            Band{{.from = 40.f,     .to = 130.f}},
            Band{{.from = 130.f,    .to = 350.f}},
            Band{{.from = 350.f,    .to = 1200.f}},
            Band{{.from = 1200.f,   .to = 4000.f}},
            Band{{.from = 4000.f,   .to = 14000.f}}
        };

        monitor = std::make_unique<DesktopSpotifyMonitor>();
        monitor->Start([this](std::string_view url) {
            this->HandleMonitorCallback(url);
        });

        httpServer.Start("127.0.0.1", 8080, "../web");

        audio.Start([this](std::span<const float> samples) {
            this->HandleAudioCallback(samples);
        });

        Run();
    }

    void Application::Run() {
        running = true;

        auto last = std::chrono::steady_clock::now();
        while (running) {
            auto now = std::chrono::steady_clock::now();
            if (now - last >= std::chrono::milliseconds(2'000)) {
                SendColors();
                last = now;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    }

    void Application::HandleAudioCallback(std::span<const float> samples) {
        for (const auto& e : samples) {
            if (dataBuffer.size() == sampleSize) {
                ProcessSamples();
                dataBuffer.clear();
            }
            dataBuffer.push_back(e);
        }
    }

    void Application::HandleMonitorCallback(std::string_view url) {
        std::vector<std::byte> data = http.Get(url);
        Image image = Image::FromBytes(data);
        std::vector colors = color.ExtractColors(image, COLOR_COUNT);

        std::lock_guard lock(colorMutex);

        currentColors = { .colorCount = COLOR_COUNT };
        std::copy_n(colors.begin(), COLOR_COUNT, currentColors.colors);
    }

    void Application::ProcessSamples() {
        float loudness = CalculateLoudness(dataBuffer);
        ComputeFFT(dataBuffer, magsBuffer);
        UpdateBands();

        protocol::AudioPacket message{ .loudness = loudness };
        std::ranges::transform(bands, message.bands, [](const Band& b) {
            return b.Value();
        });

        client.Send(std::as_bytes(std::span{&message, 1}));
    }

    void Application::SendColors() {
        std::lock_guard lock(colorMutex);
        client.Send(std::as_bytes(std::span{&currentColors, 1}));
    }

    float Application::CalculateLoudness(std::span<const float> samples) {
        float loudness = 0.f;
        for (const float& sample : samples) {
            loudness += sample * sample;
        }
        loudness = std::sqrt(loudness / static_cast<float>(samples.size()));
        return loudness;
    }

    void Application::DiscreteFourierTransform(std::span<const float> samples, std::span<float> output) {
        const size_t N = samples.size();
        const size_t nyquist = N / 2 + 1;

        for (size_t k = 0; k < nyquist; ++k) {
            float re{}, im{};
            for (size_t n = 0; n < N; ++n) {
                float phi = static_cast<float>(k) * static_cast<float>(n) / static_cast<float>(N) * 2.f * std::numbers::pi;
                re += samples[n] * std::cos(phi);
                im -= samples[n] * std::sin(phi);
            }
            output[k] = std::sqrt(re * re + im * im) / static_cast<float>(N);
            if (k > 0 && k < N / 2) {
                output[k] *= 2.f;
            }
        }
    }

    void Application::ComputeFFT(std::span<const float> samples, std::span<float> output) {
        auto z = FastFourierTransform(samples);
        const size_t N = z.size();
        const size_t nyquist = N / 2 + 1;
        for (size_t k = 0; k < nyquist; ++k) {
            output[k] = std::sqrt(z[k].real() * z[k].real() + z[k].imag() * z[k].imag()) / static_cast<float>(N);
            if (k > 0 && k < N / 2) {
                output[k] *= 2.f;
            }
        }
    }

    std::vector<std::complex<float>> Application::FastFourierTransform(std::span<const float> samples) {
        const size_t N = samples.size();
        const size_t M = N / 2;

        if (N == 0) {
            return {};
        }

        if (N == 1) {
            return {std::complex{samples[0], 0.f}};
        }

        if (!std::has_single_bit(N)) {
            throw std::runtime_error("Samples size must be a multiple of 2!");
        }

        std::vector<float> odd(M);
        std::vector<float> even(M);

        for (size_t i = 0; i < M; ++i) {
            even[i] = samples[i * 2];
            odd[i] = samples[i * 2 + 1];
        }

        std::vector<std::complex<float>> E = FastFourierTransform(even);
        std::vector<std::complex<float>> O = FastFourierTransform(odd);
        std::vector<std::complex<float>> X(N);

        for (size_t k = 0; k < M; ++k) {
            float phi = std::numbers::pi * 2.f * k / static_cast<float>(N);
            std::complex twiddleFactor = {std::cos(phi), -std::sin(phi)};
            X[k] = E[k] + twiddleFactor * O[k];
            X[k + M] = E[k] - twiddleFactor * O[k];
        }

        return X;
    }

    void Application::UpdateBands() {
        for (auto& band : bands) {
            band.Update(magsBuffer, audio.SampleRate(), sampleSize);
            // std::cout << "Band: " << band.Value() << "\n";
        }
        // std::cout << "\n";
    }
}
