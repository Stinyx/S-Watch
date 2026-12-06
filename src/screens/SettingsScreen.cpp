#include "SettingsScreen.h"
#include "hardware/Display.h"
#include "graphics/Draw.h"
#include "Screens.h"
#include "services/ScreenManager.h"
#include "services/SettingsManager.h"

SettingsScreen::SettingsScreen() {
    for (uint8_t i = 0; i < settingsManager.settings.size(); i++) {
        newSelection(
            const_cast<char*>(settingsManager.settings[i].name),
            [](){}
        );
    }
}

// Reset current menu selection upon entering the menu
void SettingsScreen::enter() {
    reset();
}

// Handle the input on the current screen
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
            break;
        
        case Input::Back:
            screenManager.setScreen(mainMenuScreen);
            break;

        default:
            break;
    }
}

// Draw the screen upon first entering it 
void SettingsScreen::draw() {
    display.setFullWindow();
    display.firstPage();

    do {
        drawing.fill(FULLSCREEN);
        drawing.drawText("SETTINGS", 15, 25);

        drawMenuItems();

    } while (display.nextPage());
}

// Partially update the screen after button interactions
void SettingsScreen::update() {

    drawing.setPartial(0, 40, 200, 200);
    display.firstPage();
    do{
        drawing.fill(0, 40, 200, 200);
        
        drawMenuItems();

    }while(display.nextPage());       

}