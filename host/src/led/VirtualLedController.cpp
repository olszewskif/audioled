#include "VirtualLedController.hpp"

#include "../json.hpp"

namespace audioled::led {
    VirtualLedController::VirtualLedController(net::HttpServer &server)
        : server(server) {
        server.RegisterMethod(net::HttpMethod::Get, "/api/live/audio", [this](const net::HttpRequest& req) {
            nlohmann::json json = {
                {"audio", {
                    {"loudness", audio.loudness},
                    {"bands", audio.bands}}
                }
            };
            return net::HttpResponse{
                .body = json.dump()
            };
        });
    }

    void VirtualLedController::Send(const Data &data) {
        if (std::holds_alternative<AudioData>(data)) {
            audio = get<AudioData>(data);
        }
        if (std::holds_alternative<ColorData>(data)) {
            color = get<ColorData>(data);
        }
        if (std::holds_alternative<ConfigData>(data)) {
            config = get<ConfigData>(data);
        }
    }
}
