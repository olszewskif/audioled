#pragma once
#include <vector>

#include "ILedController.hpp"

namespace audioled {
    class SimpleLedController : public ILedController {
    public:
        void Init(std::vector<int> ledPins);
        void Pulse(float intensity) override;
    private:
        std::vector<int> pins{};
        float runningMax{0.02f};
        float smoothed{0.0f};
    };
}
