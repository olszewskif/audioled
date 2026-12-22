#include "Application.hpp"
#include <Arduino.h>
#include <iostream>
#include <WiFi.h>

#include "Secrets.hpp"
#include "SimpleLedController.hpp"

namespace audioled {

    void Application::Init() {
        Serial.begin(115200);

        WiFi.mode(WIFI_STA);
        WiFi.begin(secrets::ssid, secrets::password);
        while (WiFi.status() != WL_CONNECTED) {
            delay(1000);
            Serial.println("Connecting to wifi...");
        }
        Serial.println("Successfully connected!");

        WiFi.setSleep(false);

        auto simple = std::make_unique<SimpleLedController>();
        simple->Init({ 4, 16, 17, 5, 18 });
        leds = std::move(simple);

        server.Start(8080);
    }

    void Application::Update() {
        HandleIncomingPackets();
    }

    void Application::HandleIncomingPackets() {
        std::uint32_t size = server.Receive(buffer);
        if (size == 0) return;

        auto type = static_cast<protocol::PacketType>(buffer[0]);

        switch (type) {
            case protocol::PacketType::AudioPacket: {
                if (size != sizeof(protocol::AudioPacket)) return;
                protocol::AudioPacket data;
                memcpy(&data, buffer.data(), size);

                leds->Pulse(data.bands[0]);

                break;
            }
            case protocol::PacketType::ColorPacket: {
                if (size != sizeof(protocol::ColorPacket)) return;
                protocol::ColorPacket data;
                memcpy(&data, buffer.data(), size);

                // Update colors
                for (auto& c : data.colors) {
                    // Serial.printf("\033[48;2;%u;%u;%um      \033[0m\n", c.R(), c.G(), c.B());
                }

                break;
            }
            case protocol::PacketType::ConfigPacket: {
                if (size != sizeof(protocol::ConfigPacket)) return;
                protocol::ConfigPacket data;
                memcpy(&data, buffer.data(), size);

                Serial.printf("CONFIG CHANGE: %f INTENSITY", data.intensity);
                break;
            }
            default: break;
        }

    }
}
