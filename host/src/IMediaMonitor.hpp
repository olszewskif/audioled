#pragma once
#include <functional>
#include <string>

namespace audioled {
    class IMediaMonitor {
    public:
        virtual ~IMediaMonitor() = default;
        virtual void Start(const std::function<void(std::string_view)>& cb) = 0;
    };
}
