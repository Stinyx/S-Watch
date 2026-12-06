
#pragma once

#include "app/Menu.h"

class SettingsScreen : public Menu {
public:
    explicit SettingsScreen();

    bool showsSettingValues() const override {
        return true;
    }

    void enter() override;
    void update() override;
    void handleInput(Input input) override;
    void draw() override;
};
