
#include "SettingChangeScreen.h"
#include "hardware/Display.h"
#include "graphics/Draw.h"
#include "Screens.h"
#include "services/ScreenManager.h"
#include "services/SettingsManager.h"

SettingChangeScreen::SettingChangeScreen() {}

// Build the menu after SettingsManager has initialized.
void SettingChangeScreen::enter() {
    clearSelections();

    for (const Setting& setting : settingsManager.settings) {
        newSelection(setting.name, [](){});
    }

    reset();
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
            screenManager.setScreen(settingChangeScreen);
            break;

        case Input::Back:
            screenManager.setScreen(mainMenuScreen);
            break;

        default:
            break;
    }
}

void SettingChangeScreen::draw() {
    display.setFullWindow();
    display.firstPage();
    const char* settingName = settingsManager.

    do {
        drawing.fill(FULLSCREEN);
        drawing.drawText("SETTINGS", 15, 25);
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
