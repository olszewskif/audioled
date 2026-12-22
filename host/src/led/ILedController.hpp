#pragma once
#include <Protocol.hpp>
#include <variant>

#include "../model/Model.hpp"

namespace audioled::led {

    using Data = std::variant<AudioData, ColorData, ConfigData>;

    class ILedController {
    public:
        virtual ~ILedController() = default;
        virtual void Send(const Data& data) = 0;
    };
}
