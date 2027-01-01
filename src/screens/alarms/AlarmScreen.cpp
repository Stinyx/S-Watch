#include "AlarmScreen.h"

#include "screens/Screens.h"
#include "services/AlarmManager.h"
#include "services/ScreenManager.h"
#include "graphics/Draw.h"
#include "hardware/Display.h"

#include <cstdio>

AlarmScreen alarmScreen;

static const char* repeatName(AlarmRepeat repeat) {
    switch (repeat) {
        case AlarmRepeat::Once:
            return "Once";

        case AlarmRepeat::Daily:
            return "Daily";

        case AlarmRepeat::Weekly:
            return "Weekly";

        case AlarmRepeat::Monthly:
            return "Monthly";
    }

    return "Once";
}

void AlarmScreen::enter() {
    selectedIndex = 0;
    listOffset = 0;
}

void AlarmScreen::update() {
    draw();
}

void AlarmScreen::draw() {
    drawList();
}

void AlarmScreen::drawList() {
    display.setFullWindow();
    display.firstPage();

    do {
        drawing.fill(FULLSCREEN);

        drawing.drawText("ALARMS", 10, 25);

        auto& alarms = alarmManager.getAlarms();

        int totalItems = alarms.size() + 1;

        if (selectedIndex >= totalItems) {
            selectedIndex = totalItems - 1;
        }

        if (selectedIndex < 0) {
            selectedIndex = 0;
        }

        if (selectedIndex < listOffset) {
            listOffset = selectedIndex;
        }

        if (selectedIndex >= listOffset + 5) {
            listOffset = selectedIndex - 4;
        }

        for (int row = 0; row < 5; row++) {
            int index = listOffset + row;

            if (index >= totalItems) {
                break;
            }

            int y = 65 + row * 25;

            if (index == selectedIndex) {
                display.drawRect(5, y - 17, 190, 23, GxEPD_BLACK);
            }

            if (index == alarms.size()) {
                drawing.drawText("+ Add alarm", 15, y);
            } else {
                const Alarm& alarm = alarms[index];

                char timeText[8];

                snprintf(
                    timeText,
                    sizeof(timeText),
                    "%02u:%02u",
                    alarm.hour,
                    alarm.minute
                );

                drawing.drawText(timeText, 15, y);

                drawing.drawText(
                    alarm.enabled ? repeatName(alarm.repeat) : "Disabled",
                    100,
                    y
                );
            }
        }

        drawing.drawText("UP/DOWN  SELECT  BACK", 10, 195);

    } while (display.nextPage());
}

void AlarmScreen::handleInput(Input input) {
    auto& alarms = alarmManager.getAlarms();

    int totalItems = alarms.size() + 1;

    switch (input) {
        case Input::Up:
            selectedIndex--;

            if (selectedIndex < 0) {
                selectedIndex = totalItems - 1;
            }

            draw();
            break;

        case Input::Down:
            selectedIndex++;

            if (selectedIndex >= totalItems) {
                selectedIndex = 0;
            }

            draw();
            break;

        case Input::Select:
            if (selectedIndex == alarms.size()) {
                if (alarms.size() >= AlarmManager::MAX_ALARMS) {
                    break;
                }

                alarmManager.addAlarm();

                alarmEditScreen.open(
                    alarms.size() - 1,
                    true
                );
            } else if (!alarms.empty()) {
                alarmEditScreen.open(
                    selectedIndex,
                    false
                );
            }
            break;

        case Input::Back:
            screenManager.setScreen(clockScreen);
            break;

        default:
            break;
    }
}