#pragma once

namespace audioled {
    class ILedController {
    public:
        virtual ~ILedController() = default;
        virtual void Pulse(float intensity) = 0;
    };
}