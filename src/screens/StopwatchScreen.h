#pragma once

#include "app/Screen.h"

class StopwatchScreen : public Screen {
public:
    void enter() override;
    void update() override;
    void handleInput(Input input) override;
    void draw() override;

private:
    bool running = false;

    unsigned long startMillis = 0;
    unsigned long elapsedBeforeStart = 0;
    unsigned long lastDrawnSecond = 0;

    unsigned long getElapsedSeconds() const;

    void drawTimePartial();
    void drawStatusPartial();
};