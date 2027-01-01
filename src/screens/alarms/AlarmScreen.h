#pragma once

#include "app/Screen.h"

class AlarmScreen : public Screen {
public:
    void enter() override;
    void update() override;
    void handleInput(Input input) override;
    void draw() override;

private:
    int selectedIndex = 0;
    int listOffset = 0;

    void drawList();
};

extern AlarmScreen alarmScreen;