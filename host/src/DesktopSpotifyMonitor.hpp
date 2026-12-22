#pragma once
#include <memory>
#include <sdbus-c++/IProxy.h>

#include "IMediaMonitor.hpp"

namespace audioled {
    class DesktopSpotifyMonitor : public IMediaMonitor {
    public:
        DesktopSpotifyMonitor();
        void Start(const std::function<void(std::string_view)>& cb) override;
    private:
        std::function<void(std::string)> callback{};
        std::unique_ptr<sdbus::IProxy> proxy{};
    };
}
