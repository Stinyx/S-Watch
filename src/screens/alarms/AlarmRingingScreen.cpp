#include "AlarmRingingScreen.h"

#include "screens/Screens.h"
#include "services/AlarmManager.h"
#include "services/ScreenManager.h"
#include "graphics/Draw.h"
#include "hardware/Display.h"

AlarmRingingScreen alarmRingingScreen;

void AlarmRingingScreen::setReturnScreen(Screen& screen) {
    returnScreen = &screen;
}

void AlarmRingingScreen::enter() {
    // Keep the return screen set by the caller.
}

void AlarmRingingScreen::draw() {
    display.setFullWindow();
    display.firstPage();

    do {
        drawing.fill(FULLSCREEN);

        drawing.drawText("ALARM!", 65, 30);

        drawing.drawTime(
            20,
            65,
            alarmManager.getRingingHour(),
            alarmManager.getRingingMinute()
        );

        drawing.drawText("Press any button", 20, 165);
        drawing.drawText("to dismiss", 50, 185);

    } while (display.nextPage());
}

void AlarmRingingScreen::handleInput(Input input) {
    if (input == Input::None) {
        return;
    }

    alarmManager.dismiss();

    if (returnScreen != nullptr) {
        screenManager.setScreen(*returnScreen);
    } else {
        screenManager.setScreen(clockScreen);
    }
}