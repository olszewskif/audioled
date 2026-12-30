#include "Application.hpp"

#include "audio/MiniAudioCapture.hpp"
#include "led/UdpLedController.hpp"
#include "led/VirtualLedController.hpp"
#include "media/DesktopSpotifyMonitor.hpp"
#include "media/MedianCutExtractor.hpp"

namespace audioled {
    Application::Application()
        : audioManager(std::make_unique<audio::MiniAudioCapture>("alsa_output.pci-0000_01_00.1.hdmi-stereo.monitor", 44100, audio::AudioFormat::f32), ledManager, 1024),
          apiController(httpServer, ledManager),
          mediaManager(std::make_unique<media::DesktopSpotifyMonitor>(), std::make_unique<media::MedianCutExtractor>(), ledManager){
        httpServer.Start("127.0.0.1", 8080, "../web");
        ledManager.AddController(std::make_unique<led::UdpLedController>("192.168.1.224", 8080));
        ledManager.AddController(std::make_unique<led::VirtualLedController>(httpServer));

        Run();
    }

    void Application::Run() {
        running = true;

        auto last = std::chrono::steady_clock::now();
        while (running) {
            auto now = std::chrono::steady_clock::now();
            if (now - last >= std::chrono::milliseconds(2'000)) {
                // Send colors
                last = now;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    }
}
