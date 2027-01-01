#pragma once

#include "app/Screen.h"

class AlarmEditScreen : public Screen {
public:
    void open(int index, bool isCreating);

    void enter() override;
    void update() override;
    void handleInput(Input input) override;
    void draw() override;

private:
    int selectedIndex = 0;
    int selectedField = 0;

    bool creating = false;

    void drawEditor();
    void changeSelectedValue(int direction);
    void saveAndReturn();
    void deleteSelected();
    void drawEditorPartial();
    void drawEditorPartialAll();
};

extern AlarmEditScreen alarmEditScreen;