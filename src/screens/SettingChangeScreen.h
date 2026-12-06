#pragma once

#include "app/Menu.h"

class SettingChangeScreen : public Menu {
public:
    explicit SettingChangeScreen();

    bool showsSettingValues() const override {
        return true;
    }

    void enter() override;
    void update() override;
    void handleInput(Input input) override;
    void draw() override;
};
