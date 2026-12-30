#include "LedManager.hpp"

namespace audioled::led {
    void LedManager::AddController(std::unique_ptr<ILedController> controller) {
        controllers.emplace_back(std::move(controller));
    }

    void LedManager::Send(const Data &data) {
        for (auto& e : controllers) {
            if (e) {
                e->Send(data);
            }
        }
    }
}
