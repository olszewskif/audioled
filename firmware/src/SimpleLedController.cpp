#include "SimpleLedController.hpp"
#include <algorithm>
#include <Arduino.h>

namespace audioled {

    void SimpleLedController::Init(std::vector<int> ledPins) {
        pins = std::move(ledPins);
        for (const auto& e : pins) {
            pinMode(e, OUTPUT);
            analogWrite(e, 0);
        }
    }

    void SimpleLedController::Pulse(float intensity) {
        if (pins.empty()) return;

        // Auto-gain so any Spotify volume uses the full LED range
        if (intensity > runningMax) {
            runningMax = intensity;
        } else {
            runningMax = std::max(runningMax * 0.996f, 0.015f);
        }

        // Noise gate so silence turns LEDs cleanly off
        float normalized = (intensity < 0.002f)
            ? 0.0f
            : std::clamp(intensity / runningMax, 0.0f, 1.0f);

        // Fast jump on beats, smooth fade-out tail
        smoothed = std::max(normalized, smoothed * 0.85f);

        // Boost contrast so beats visibly expand outward and fade back in
        float scaled = (smoothed * smoothed) * static_cast<float>((pins.size() + 1) / 2);

        size_t size = pins.size();
        size_t levels = (size + 1) / 2;
        for (size_t i = 0; i < levels; ++i) {
            size_t ringFromCenter = levels - 1 - i;
            float fill = std::clamp(scaled - static_cast<float>(ringFromCenter), 0.0f, 1.0f);
            int brightness = static_cast<int>(fill * fill * 255.0f);

            analogWrite(pins[i], brightness);
            analogWrite(pins[size - 1 - i], brightness);
        }
    }
}
