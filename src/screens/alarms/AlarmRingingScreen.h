#pragma once

#include "app/Screen.h"

class AlarmRingingScreen : public Screen {
public:
    void setReturnScreen(Screen& screen);

    void enter() override;
    void handleInput(Input input) override;
    void draw() override;

private:
    Screen* returnScreen = nullptr;
};

extern AlarmRingingScreen alarmRingingScreen;