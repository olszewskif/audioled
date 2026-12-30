#include "ApiController.hpp"
#include "../json.hpp"

namespace audioled {
    ApiController::ApiController(net::HttpServer& server, led::LedManager& manager)
        : server(server), manager(manager) {
        server.RegisterMethod(net::HttpMethod::Post, "/config", [this](const net::HttpRequest& req) {
            return UpdateConfig(req);
        });
    }

    net::HttpResponse ApiController::UpdateConfig(const net::HttpRequest &request) {
        auto body = nlohmann::json::parse(request.body);
        auto intensity = body.at("intensity").get<float>();

        ConfigData config = {.intensity = intensity};
        manager.Send(config);

        return {};
    }
}
