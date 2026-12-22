#include "ApiController.hpp"
#include "../json.hpp"

namespace audioled {
    ApiController::ApiController(ApiContext& context)
        : context(context) {

        context.server.RegisterMethod(HttpMethod::Post, "/config", [this](const HttpRequest& req) {
            return UpdateConfig(req);
        });
    }

    HttpResponse ApiController::UpdateConfig(const HttpRequest &request) {
        auto body = nlohmann::json::parse(request.body);
        auto intensity = body.at("intensity").get<float>();

        Config config{.intensity = intensity};
        context.configService.UpdateConfig(config);

        return {};
    }
}
