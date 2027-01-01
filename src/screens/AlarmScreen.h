#pragma once

#include "app/Screen.h"

class AlarmScreen : public Screen {
public:
    void enter() override;
    void update() override;
    void handleInput(Input input) override;
    void draw() override;

private:
    bool editing = false;
    bool creating = false;

    int selectedIndex = 0;
    int selectedField = 0;
    int listOffset = 0;

    void drawList();
    void drawEditor();
    void drawRinging();

    void startEditing(int index);
    void saveEditing();
    void deleteSelected();

    void changeSelectedValue(int direction);

    void returnToClock();
};

extern AlarmScreen alarmScreen;