#include "AlarmEditScreen.h"

#include "screens/Screens.h"
#include "services/AlarmManager.h"
#include "services/ScreenManager.h"
#include "graphics/Draw.h"
#include "hardware/Display.h"

#include <cstdio>

AlarmEditScreen alarmEditScreen;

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

static const char* weekdayName(uint8_t day) {
    static const char* days[] = {
        "Sunday",
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday",
        "Saturday"
    };

    return days[day % 7];
}

void AlarmEditScreen::open(int index, bool isCreating) {
    selectedIndex = index;
    selectedField = 0;
    creating = isCreating;

    screenManager.setScreen(*this);
}

void AlarmEditScreen::enter() {
    // The values are configured by open().
}

void AlarmEditScreen::update() {
}

void AlarmEditScreen::draw() {
    drawEditor();
}

void AlarmEditScreen::drawEditor() {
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

        drawing.drawText(
            alarm.enabled ? "Enabled: Yes" : "Enabled: No",
            10,
            144
        );

        drawing.drawText("Delete alarm", 10, 166);

        if (selectedField == 4) {
            display.drawRect(5, 83, 190, 22, GxEPD_BLACK);
        }
        else if (selectedField == 5 &&
                 (alarm.repeat == AlarmRepeat::Weekly ||
                  alarm.repeat == AlarmRepeat::Monthly)) {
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

// Partially redraws only the currently selected field.
void AlarmEditScreen::drawEditorPartial() {
    Alarm& alarm = alarmManager.getAlarm(selectedIndex);

    int x = 5;
    int y = 0;
    int height = 22;

    // Time digits.
    if (selectedField < 4) {
        drawing.setPartial(10, 30, 180, 48);

        display.firstPage();

        do {
            drawing.fill(10, 30, 180, 48);

            drawing.drawTimeEditor(
                20,
                38,
                alarm.hour,
                alarm.minute,
                selectedField
            );

        } while (display.nextPage());

        return;
    }

    // Repeat field.
    if (selectedField == 4) {
        y = 83;
    }
    // Day field.
    else if (selectedField == 5) {
        y = 105;
    }
    // Enabled field.
    else if (selectedField == 6) {
        y = 127;
    }
    // Delete field.
    else if (selectedField == 7) {
        y = 149;
    }

    drawing.setPartial(x, y, 190, height);

    display.firstPage();

    do {
        drawing.fill(x, y, 190, height);

        char buffer[32];

        if (selectedField == 4) {
            snprintf(
                buffer,
                sizeof(buffer),
                "Repeat: %s",
                repeatName(alarm.repeat)
            );

            drawing.drawText(buffer, 10, 100);
            display.drawRect(5, 83, 190, 22, GxEPD_BLACK);
        }
        else if (selectedField == 5) {
            if (alarm.repeat == AlarmRepeat::Weekly) {
                snprintf(
                    buffer,
                    sizeof(buffer),
                    "Day: %s",
                    weekdayName(alarm.weekday)
                );
            }
            else {
                snprintf(
                    buffer,
                    sizeof(buffer),
                    "Day: %u",
                    alarm.dayOfMonth
                );
            }

            drawing.drawText(buffer, 10, 122);
            display.drawRect(5, 105, 190, 22, GxEPD_BLACK);
        }
        else if (selectedField == 6) {
            drawing.drawText(
                alarm.enabled ? "Enabled: Yes" : "Enabled: No",
                10,
                144
            );

            display.drawRect(5, 127, 190, 22, GxEPD_BLACK);
        }
        else if (selectedField == 7) {
            drawing.drawText("Delete alarm", 10, 166);
            display.drawRect(5, 149, 190, 22, GxEPD_BLACK);
        }

    } while (display.nextPage());
}


// Partially redraws the editor content when moving the selection.
void AlarmEditScreen::drawEditorPartialAll() {
    Alarm& alarm = alarmManager.getAlarm(selectedIndex);

    drawing.setPartial(0, 30, 200, 150);

    display.firstPage();

    do {
        drawing.fill(0, 30, 200, 150);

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

        drawing.drawText(
            alarm.enabled ? "Enabled: Yes" : "Enabled: No",
            10,
            144
        );

        drawing.drawText("Delete alarm", 10, 166);

        if (selectedField == 4) {
            display.drawRect(5, 83, 190, 22, GxEPD_BLACK);
        }
        else if (selectedField == 5) {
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

void AlarmEditScreen::changeSelectedValue(int direction) {
    Alarm& alarm = alarmManager.getAlarm(selectedIndex);

    if (selectedField < 4) {
        int hourTens = alarm.hour / 10;
        int hourOnes = alarm.hour % 10;

        int minuteTens = alarm.minute / 10;
        int minuteOnes = alarm.minute % 10;

        switch (selectedField) {
            case 0: {
                int maximumTens = hourOnes <= 3 ? 2 : 1;

                hourTens += direction;

                if (hourTens > maximumTens) {
                    hourTens = 0;
                } else if (hourTens < 0) {
                    hourTens = maximumTens;
                }

                break;
            }

            case 1:
                hourOnes += direction;

                if (hourOnes > (hourTens == 2 ? 3 : 9)) {
                    hourOnes = 0;
                } else if (hourOnes < 0) {
                    hourOnes = hourTens == 2 ? 3 : 9;
                }

                break;

            case 2:
                minuteTens = (minuteTens + direction + 6) % 6;
                break;

            case 3:
                minuteOnes = (minuteOnes + direction + 10) % 10;
                break;
        }

        alarm.hour = hourTens * 10 + hourOnes;
        alarm.minute = minuteTens * 10 + minuteOnes;

        return;
    }

    if (selectedField == 4) {
        int repeat = static_cast<int>(alarm.repeat);

        repeat = (repeat + direction + 4) % 4;

        alarm.repeat = static_cast<AlarmRepeat>(repeat);

        // Skip the day field when switching to Once or Daily.
        if (alarm.repeat == AlarmRepeat::Once ||
            alarm.repeat == AlarmRepeat::Daily) {
            if (selectedField == 5) {
                selectedField = 6;
            }
        }

        return;
    }

    if (selectedField == 5) {
        if (alarm.repeat == AlarmRepeat::Weekly) {
            alarm.weekday =
                (alarm.weekday + direction + 7) % 7;
        }
        else if (alarm.repeat == AlarmRepeat::Monthly) {
            alarm.dayOfMonth =
                ((alarm.dayOfMonth - 1 + direction + 31) % 31) + 1;
        }

        return;
    }

    if (selectedField == 6) {
        alarm.enabled = !alarm.enabled;
    }
}

void AlarmEditScreen::saveAndReturn() {
    alarmManager.save();

    screenManager.setScreen(alarmScreen);
}

void AlarmEditScreen::deleteSelected() {
    alarmManager.deleteAlarm(selectedIndex);

    screenManager.setScreen(alarmScreen);
}

void AlarmEditScreen::handleInput(Input input) {
    Alarm& alarm = alarmManager.getAlarm(selectedIndex);

    switch (input) {
        case Input::Up:
            changeSelectedValue(1);

            if (selectedField == 4) {
                // Repeat changes can show or hide the Day field.
                drawEditorPartialAll();
            } else {
                drawEditorPartial();
            }

            break;

        case Input::Down:
            changeSelectedValue(-1);

            if (selectedField == 4) {
                drawEditorPartialAll();
            } else {
                drawEditorPartial();
            }

            break;

        case Input::Select:
            if (selectedField == 7) {
                deleteSelected();
                return;
            }

            selectedField++;

            if (selectedField == 5 &&
                (alarm.repeat == AlarmRepeat::Once ||
                 alarm.repeat == AlarmRepeat::Daily)) {
                selectedField = 6;
            }

            if (selectedField > 7) {
                selectedField = 0;
            }

            drawEditorPartialAll();
            break;

        case Input::Back:
            saveAndReturn();
            break;

        default:
            break;
    }
}
