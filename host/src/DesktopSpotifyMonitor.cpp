#include "DesktopSpotifyMonitor.hpp"

#include <iostream>
#include <sdbus-c++/sdbus-c++.h>

namespace audioled {
    DesktopSpotifyMonitor::DesktopSpotifyMonitor() {
        sdbus::ServiceName service{"org.mpris.MediaPlayer2.spotify"};
        sdbus::ObjectPath objectPath{"/org/mpris/MediaPlayer2"};
        auto conn = sdbus::createSessionBusConnection();
        proxy = sdbus::createProxy(std::move(conn), std::move(service), std::move(objectPath));
    }

    void DesktopSpotifyMonitor::Start(const std::function<void(std::string_view)>& cb) {
        callback = cb;
        sdbus::InterfaceName interfaceName{"org.freedesktop.DBus.Properties"};

        proxy->uponSignal("PropertiesChanged").onInterface(interfaceName)
                .call([this](const std::string& interfaceName,
                         const std::map<std::string, sdbus::Variant>& changedProperties,
                         const std::vector<std::string>& invalidatedProperties) {

                    for (auto& [key, val] : changedProperties) {
                        auto data = val.get<std::map<std::string, sdbus::Variant>>();
                        for (auto& [k, v] : data) {
                            if (k == "mpris:artUrl") {
                                auto link = v.get<std::string>();
                                callback(link);
                            }
                        }
                    }
                });
    }
}
