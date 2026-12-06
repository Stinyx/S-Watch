
#include "SettingChangeScreen.h"
#include "hardware/Display.h"
#include "graphics/Draw.h"
#include "Screens.h"
#include "services/ScreenManager.h"
#include "services/SettingsManager.h"

SettingChangeScreen::SettingChangeScreen() {}

void SettingChangeScreen::setSettingIndex(uint8_t index) {
    settingIndex = index;
}

// Build a list of values for the selected setting.
void SettingChangeScreen::enter() {
    clearSelections();

    if (settingIndex >= settingsManager.settings.size()) {
        return;
    }

    const Setting& setting = settingsManager.settings[settingIndex];

    if (setting.type == SettingType::Bool) {
        newSelection("OFF", [](){});
        newSelection("ON", [](){});
    }
    else if (setting.type == SettingType::Choice) {
        for (uint8_t i = 0; i < setting.choiceCount; i++) {
            newSelection(setting.choices[i], [](){});
        }
    }

    // Highlight the currently saved value.
    if (setting.type == SettingType::Bool) {
        // OFF = 0, ON = 1
        if (setting.boolValue) {
            moveDown();
        }
    }
    else {
        for (uint8_t i = 0; i < setting.choiceValue; i++) {
            moveDown();
        }
    }
}

void SettingChangeScreen::handleInput(Input input) {
    switch (input) {
        case Input::Up:
            moveUp();
            update();
            break;

        case Input::Down:
            moveDown();
            update();
            break;

        case Input::Select:
            settingsManager.setSettingValue(
                settingIndex,
                getSelected()
            );

            screenManager.setScreen(settingsScreen);
            break;

        case Input::Back:
            screenManager.setScreen(settingsScreen);
            break;

        default:
            break;
    }
}

void SettingChangeScreen::draw() {
    display.setFullWindow();
    display.firstPage();

    const char* settingName = "SETTING";

    if (settingIndex < settingsManager.settings.size()) {
        settingName = settingsManager.settings[settingIndex].name;
    }

    do {
        drawing.fill(FULLSCREEN);
        drawing.drawText((char*)settingName, 15, 25);
        drawMenuItems();
    } while (display.nextPage());
}

void SettingChangeScreen::update() {
    drawing.setPartial(0, 40, 200, 200);
    display.firstPage();

    do {
        drawing.fill(0, 40, 200, 200);
        drawMenuItems();
    } while (display.nextPage());
}
