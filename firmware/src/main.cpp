#include "Application.hpp"

static audioled::Application application{};

void setup() {
    application.Init();
}

void loop() {
    application.Update();
}