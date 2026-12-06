
#include "SettingsScreen.h"
#include "hardware/Display.h"
#include "graphics/Draw.h"
#include "Screens.h"
#include "services/ScreenManager.h"
#include "services/SettingsManager.h"

SettingsScreen::SettingsScreen() {}

// Build the menu after SettingsManager has initialized.
void SettingsScreen::enter() {
    clearSelections();

    for (const Setting& setting : settingsManager.settings) {
        newSelection(setting.name, [](){});
    }

    reset();
}

void SettingsScreen::handleInput(Input input) {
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
            settingsManager.changeSetting(getSelected());
            update();
            break;

        case Input::Back:
            screenManager.setScreen(mainMenuScreen);
            break;

        default:
            break;
    }
}

void SettingsScreen::draw() {
    display.setFullWindow();
    display.firstPage();

    do {
        drawing.fill(FULLSCREEN);
        drawing.drawText("SETTINGS", 15, 25);
        drawMenuItems();
    } while (display.nextPage());
}

void SettingsScreen::update() {
    drawing.setPartial(0, 40, 200, 200);
    display.firstPage();

    do {
        drawing.fill(0, 40, 200, 200);
        drawMenuItems();
    } while (display.nextPage());
}
