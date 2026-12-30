#pragma once
#include <functional>
#include <string>

namespace audioled::media {

    using MonitorCallback = std::function<void(std::string_view)>;

    class IMediaMonitor {
    public:
        virtual ~IMediaMonitor() = default;
        virtual void Start(MonitorCallback callback) = 0;
    };
}
