#pragma once
#include "ConfigService.hpp"

namespace audioled {
    struct ApiContext {
        HttpServer& server;
        ConfigService& configService;
    };
}
