#pragma once
#include <memory>
#include <vector>

#include "ILedController.hpp"

namespace audioled::led {
    class LedManager {
    public:
        void AddController(std::unique_ptr<ILedController> controller);
        void Send(const Data& data);
    private:
        std::vector<std::unique_ptr<ILedController>> controllers{};
    };
}
