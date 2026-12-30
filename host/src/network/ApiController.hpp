#pragma once
#include "HttpServer.hpp"
#include "../led/LedManager.hpp"

namespace audioled {
    class ApiController {
    public:
        explicit ApiController(net::HttpServer& server, led::LedManager& ledManager);
    private:
        net::HttpServer& server;
        led::LedManager& manager;

        net::HttpResponse UpdateConfig(const net::HttpRequest& request);
    };
}
