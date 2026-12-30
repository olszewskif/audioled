#pragma once

#include "network/ApiController.hpp"
#include "led/LedManager.hpp"
#include "network/HttpServer.hpp"
#include "audio/AudioManager.hpp"
#include "media/MediaManager.hpp"

namespace audioled {
    class Application {
    public:
        Application();
    private:
        bool running{};
        net::HttpServer httpServer{};
        led::LedManager ledManager{};
        ApiController apiController;
        audio::AudioManager audioManager;
        media::MediaManager mediaManager;

        void Run();
    };
}
