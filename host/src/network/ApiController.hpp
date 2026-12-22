#pragma once
#include "HttpServer.hpp"
#include "../Context.hpp"

namespace audioled {
    class ApiController {
    public:
        explicit ApiController(ApiContext& context);
    private:
        ApiContext& context;

        HttpResponse UpdateConfig(const HttpRequest& request);
    };
}
