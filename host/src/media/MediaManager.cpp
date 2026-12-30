#include "MediaManager.hpp"

namespace audioled::media {
    MediaManager::MediaManager(
        std::unique_ptr<IMediaMonitor> mediaMonitor,
        std::unique_ptr<IColorExtractor> colorExtractor,
        led::LedManager& ledManager
    )   : monitor(std::move(mediaMonitor)), extractor(std::move(colorExtractor)),
          manager(ledManager) {

        if (monitor) {
            monitor->Start([this](std::string_view url) {
                DownloadImageAndParseColors(url);
            });
        }
    }

    void MediaManager::DownloadImageAndParseColors(std::string_view url) {
        std::vector<std::byte> bytes = httpClient.Get(url);
        Image image = Image::FromBytes(bytes);
        std::vector colors = extractor->ExtractColors(image, 4);

        ColorData data{.colorCount = 4};
        std::copy_n(colors.begin(), 4, data.colors);

        manager.Send(data);
    }
}
