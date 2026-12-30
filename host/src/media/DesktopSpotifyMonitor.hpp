#pragma once
#include <memory>
#include <sdbus-c++/IProxy.h>

#include "IMediaMonitor.hpp"

namespace audioled::media {
    class DesktopSpotifyMonitor : public IMediaMonitor {
    public:
        DesktopSpotifyMonitor();
        void Start(MonitorCallback cb) override;
    private:
        MonitorCallback callback{};
        std::unique_ptr<sdbus::IProxy> proxy{};
    };
}
