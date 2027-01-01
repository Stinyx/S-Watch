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
        case AlarmRepeat::Daily:
            return "Daily";

        case AlarmRepeat::Weekly:
            return "Weekly";

        case AlarmRepeat::Monthly:
            return "Monthly";
    }

    return "Daily";
}

static const char* weekdayName(uint8_t day) {
    static const char* days[] = {
        "Sunday", "Monday", "Tuesday", "Wednesday",
        "Thursday", "Friday", "Saturday"
    };

    return days[day % 7];
}

void AlarmScreen::enter() {
    editing = false;
    creating = false;
    selectedIndex = 0;
    selectedField = 0;
    listOffset = 0;
}

void AlarmScreen::update() {
    draw();
}

void AlarmScreen::draw() {
    if (alarmManager.isRinging()) {
        drawRinging();
    }
    else if (editing) {
        drawEditor();
    }
    else {
        drawList();
    }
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
            }
            else {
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

void AlarmScreen::drawEditor() {
    Alarm& alarm = alarmManager.getAlarm(selectedIndex);

    display.setFullWindow();
    display.firstPage();

    do {
        drawing.fill(FULLSCREEN);

        drawing.drawText(
            creating ? "NEW ALARM" : "EDIT ALARM",
            10,
            20
        );

        // Four individually selectable time digits.
        drawing.drawTimeEditor(
            20,
            38,
            alarm.hour,
            alarm.minute,
            selectedField < 4 ? selectedField : -1
        );

        char buffer[32];

        snprintf(
            buffer,
            sizeof(buffer),
            "Repeat: %s",
            repeatName(alarm.repeat)
        );
        drawing.drawText(buffer, 10, 100);

        if (alarm.repeat == AlarmRepeat::Weekly) {
            snprintf(
                buffer,
                sizeof(buffer),
                "Day: %s",
                weekdayName(alarm.weekday)
            );
            drawing.drawText(buffer, 10, 122);
        }
        else if (alarm.repeat == AlarmRepeat::Monthly) {
            snprintf(
                buffer,
                sizeof(buffer),
                "Day: %u",
                alarm.dayOfMonth
            );
            drawing.drawText(buffer, 10, 122);
        }

        snprintf(
            buffer,
            sizeof(buffer),
            "Enabled: %s",
            alarm.enabled ? "Yes" : "No"
        );
        drawing.drawText(buffer, 10, 144);

        drawing.drawText("Delete alarm", 10, 166);

        // Highlight the currently selected setting.
        if (selectedField == 4) {
            display.drawRect(5, 83, 190, 22, GxEPD_BLACK);
        }
        else if (selectedField == 5 &&
                 alarm.repeat != AlarmRepeat::Daily) {
            display.drawRect(5, 105, 190, 22, GxEPD_BLACK);
        }
        else if (selectedField == 6) {
            display.drawRect(5, 127, 190, 22, GxEPD_BLACK);
        }
        else if (selectedField == 7) {
            display.drawRect(5, 149, 190, 22, GxEPD_BLACK);
        }

    } while (display.nextPage());
}

void AlarmScreen::drawRinging() {
    display.setFullWindow();
    display.firstPage();

    do {
        drawing.fill(FULLSCREEN);

        drawing.drawText("ALARM!", 45, 65);

        drawing.drawText("Wake up!", 25, 105);

        drawing.drawText("SELECT TO DISMISS", 10, 190);

    } while (display.nextPage());
}

void AlarmScreen::startEditing(int index) {
    selectedIndex = index;
    selectedField = 0;

    editing = true;
}

void AlarmScreen::saveEditing() {
    alarmManager.save();

    editing = false;
    creating = false;
}

void AlarmScreen::deleteSelected() {
    alarmManager.deleteAlarm(selectedIndex);

    editing = false;
    creating = false;

    selectedIndex = 0;
}

void AlarmScreen::returnToClock() {
    screenManager.setScreen(clockScreen);
}

void AlarmScreen::changeSelectedValue(int direction) {
    Alarm& alarm = alarmManager.getAlarm(selectedIndex);

    if (selectedField < 4) {
        int hourTens = alarm.hour / 10;
        int hourOnes = alarm.hour % 10;
        int minuteTens = alarm.minute / 10;
        int minuteOnes = alarm.minute % 10;

        switch (selectedField) {
            case 0:
                hourTens = (hourTens + direction + 3) % 3;
                break;

            case 1:
                hourOnes = (hourOnes + direction + 10) % 10;
                break;

            case 2:
                minuteTens = (minuteTens + direction + 6) % 6;
                break;

            case 3:
                minuteOnes = (minuteOnes + direction + 10) % 10;
                break;
        }

        int newHour = hourTens * 10 + hourOnes;

        // Hours must be between 00 and 23.
        if (newHour > 23) {
            if (selectedField == 0) {
                hourTens = direction > 0 ? 0 : 2;
            }
            else {
                hourOnes = direction > 0 ? 0 : 3;
            }
        }

        alarm.hour = hourTens * 10 + hourOnes;
        alarm.minute = minuteTens * 10 + minuteOnes;
    }
    else if (selectedField == 4) {
        int repeat = static_cast<int>(alarm.repeat);
        repeat = (repeat + direction + 3) % 3;

        alarm.repeat = static_cast<AlarmRepeat>(repeat);
    }
    else if (selectedField == 5) {
        if (alarm.repeat == AlarmRepeat::Weekly) {
            alarm.weekday = (alarm.weekday + direction + 7) % 7;
        }
        else if (alarm.repeat == AlarmRepeat::Monthly) {
            alarm.dayOfMonth =
                ((alarm.dayOfMonth - 1 + direction + 31) % 31) + 1;
        }
    }
    else if (selectedField == 6) {
        alarm.enabled = !alarm.enabled;
    }
}

void AlarmScreen::handleInput(Input input) {
    if (alarmManager.isRinging()) {
        if (input == Input::Select || input == Input::Back) {
            alarmManager.dismiss();
            returnToClock();
        }

        return;
    }

    auto& alarms = alarmManager.getAlarms();

    if (editing) {
        switch (input) {
            case Input::Up:
                changeSelectedValue(1);
                draw();
                break;

            case Input::Down:
                changeSelectedValue(-1);
                draw();
                break;

            case Input::Select:
                // Selecting Delete removes this alarm.
                if (selectedField == 7) {
                    deleteSelected();
                    draw();
                    break;
                }

                selectedField++;

                // Daily alarms have no day-of-week/month field.
                if (selectedField == 5 &&
                    alarmManager.getAlarm(selectedIndex).repeat == AlarmRepeat::Daily) {
                    selectedField = 6;
                }

                // Fields: 4 time digits, repeat, optional day, enabled, delete.
                if (selectedField > 7) {
                    selectedField = 0;
                }

                draw();
                break;

            case Input::Back:
                if (creating) {
                    alarmManager.deleteAlarm(selectedIndex);
                }
                else {
                    alarmManager.save();
                }

                editing = false;
                creating = false;
                draw();
                break;

            default:
                break;
        }

        return;
    }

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

                selectedIndex = alarms.size() - 1;
                creating = true;

                startEditing(selectedIndex);
            }
            else if (!alarms.empty()) {
                creating = false;
                startEditing(selectedIndex);
            }

            draw();
            break;

        case Input::Back:
            returnToClock();
            break;

        default:
            break;
    }
}