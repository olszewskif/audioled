#pragma once
#include <memory>

#include "IColorExtractor.hpp"
#include "IMediaMonitor.hpp"
#include "../led/LedManager.hpp"
#include "../network/HttpClient.hpp"

namespace audioled::media {
    class MediaManager {
    public:
        MediaManager(
            std::unique_ptr<IMediaMonitor> mediaMonitor,
            std::unique_ptr<IColorExtractor> colorExtractor,
            led::LedManager& ledManager
        );
    private:
        std::unique_ptr<IMediaMonitor> monitor{};
        std::unique_ptr<IColorExtractor> extractor{};
        led::LedManager& manager;
        net::HttpClient httpClient{};

        void DownloadImageAndParseColors(std::string_view url);
    };
}
