#pragma once

#include "app/Screen.h"
#include "services/AlarmManager.h"

class AlarmScreen : public Screen {
public:
    void enter() override;
    void draw() override;
    void update() override;
    void handleInput(Input input) override;

private:
    uint8_t selectedAlarm = 0;
    uint8_t selectedField = 0;
    bool editing = false;

    void drawList();
    void drawEditor();
    void drawRinging();
    void changeSelectedValue(int direction);
    void finishEditing();
};

extern AlarmScreen alarmScreen;
