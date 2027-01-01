
#pragma once

#include "app/Menu.h"

class SettingChangeScreen : public Menu {
public:
    explicit SettingChangeScreen();

    void setSettingIndex(uint8_t index);

    void enter() override;
    void update() override;
    void handleInput(Input input) override;
    void draw() override;

private:
    uint8_t settingIndex = 0;
};