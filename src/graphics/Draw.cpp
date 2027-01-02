#include "Draw.h"
#include "hardware/Display.h"
#include "ClockStyles.h"
#include "Images.h"
#include "services/SettingsManager.h"

// Draws a full screen image on the screen
void Draw::drawImage(const unsigned char* image){
    display.drawXBitmap(0, 0, image, 200, 200, GxEPD_BLACK);
}

// Draws a clock seven segment digit on the screen
void Draw::drawDigit(int x, int y, int digit, int style){
    display.drawXBitmap(x, y, clockStyles[style][digit], digit_width, digit_height, GxEPD_BLACK);
}

// Fills the given area with white on the screen
void Draw::fill(int x, int y, int w, int h){
    display.fillRect(x, y, w, h, GxEPD_WHITE);
}

// Creates a partial window at given coordinates on the screen
void Draw::setPartial(int x, int y, int w, int h){
    display.setPartialWindow(x, y, w, h);
}

// Draws text at given coordinates on the screen
void Draw::drawText(const char *text, int x, int y){
    display.setCursor(x, y);
    display.printf("%s", text);
}

// Draws the current time at given coordinates on the screen
// Draws the current time at given coordinates.
void Draw::drawTime(int x, int y, int style) {
    DateTime currentTime = timeManager.getCurrentTime();

    int hour = currentTime.hour;
    int minute = currentTime.minute;

    bool use24Hour =
        settingsManager.getChoiceSetting("timeFormat", 0) == 0;

    if (!use24Hour) {
        hour %= 12;

        if (hour == 0) {
            hour = 12;
        }
    }

    drawTime(x, y, hour, minute, style);
}

// Draws a supplied hour and minute using the selected clock style.
void Draw::drawTime(int x, int y, int hour, int minute, int style) {
    int digitSpacing = 5;

    style = settingsManager.getChoiceSetting("clockStyle", 0);

    hour = constrain(hour, 0, 23);
    minute = constrain(minute, 0, 59);

    char timeToString[5];

    snprintf(
        timeToString,
        sizeof(timeToString),
        "%02d%02d",
        hour,
        minute
    );

    int offset = 0;

    for (int i = 0; i < 4; i++) {
        int digit = timeToString[i] - '0';

        drawDigit(x + offset, y, digit, style);

        if (i == 1) {
            offset += digit_width + 3;

            display.drawXBitmap(
                x + offset,
                y + (digit_height - dots_height) / 2,
                dots,
                dots_width,
                dots_height,
                GxEPD_BLACK
            );

            offset += dots_width + 3;
        } else {
            offset += digit_width + digitSpacing;
        }
    }
}

void Draw::drawTimeEditor(int x, int y, int hour, int minute, int selectedDigit) {
    int digitSpacing = 5;

    char timeToString[5];

    snprintf(
        timeToString,
        sizeof(timeToString),
        "%02d%02d",
        hour,
        minute
    );

    int style = settingsManager.getChoiceSetting("clockStyle", 0);
    int offset = 0;

    for (int i = 0; i < 4; i++) {
        int digit = timeToString[i] - '0';
        int digitX = x + offset;

        // Outline the currently selected digit.
        if (i == selectedDigit) {
            display.drawRect(
                digitX - 2,
                y - 2,
                digit_width + 4,
                digit_height + 4,
                GxEPD_BLACK
            );
        }

        drawDigit(digitX, y, digit, style);

        if (i == 1) {
            offset += digit_width + 3;

            display.drawXBitmap(
                x + offset,
                y + (digit_height - dots_height) / 2,
                dots,
                dots_width,
                dots_height,
                GxEPD_BLACK
            );

            offset += dots_width + 3;
        }
        else {
            offset += digit_width + digitSpacing;
        }
    }
}

// Draw stopwatch time in MM:SS format.
void Draw::drawStopwatchTime(
    int x,
    int y,
    int minutes,
    int seconds
) {
    int digitSpacing = 5;

    int style = settingsManager.getChoiceSetting("clockStyle", 0);

    minutes = constrain(minutes, 0, 99);
    seconds = constrain(seconds, 0, 59);

    char timeToString[5];

    snprintf(
        timeToString,
        sizeof(timeToString),
        "%02d%02d",
        minutes,
        seconds
    );

    int offset = 0;

    for (int i = 0; i < 4; i++) {
        int digit = timeToString[i] - '0';

        drawDigit(x + offset, y, digit, style);

        if (i == 1) {
            offset += digit_width + 3;

            display.drawXBitmap(
                x + offset,
                y + (digit_height - dots_height) / 2,
                dots,
                dots_width,
                dots_height,
                GxEPD_BLACK
            );

            offset += dots_width + 3;
        } else {
            offset += digit_width + digitSpacing;
        }
    }
}

// Draws the current battery percentage and status at given coordinates on the screen
void Draw::drawBattery(const BatteryInfo& battery, int x, int y, bool drawVolts, bool drawUSB) {
    char buffer[48];


    if (battery.usbConnected && drawUSB) {
        drawVolts ? snprintf(buffer, sizeof(buffer), "%d%% %.2fV USB", battery.percentage, battery.voltage) : 
                    snprintf(buffer, sizeof(buffer), "%d%% USB", battery.percentage);
    }
    else {
        drawVolts ? snprintf(buffer, sizeof(buffer), "%d%% %.2fV", battery.percentage, battery.voltage) : 
                    snprintf(buffer, sizeof(buffer), "%d%%", battery.percentage);
    }


    display.setCursor(x, y);
    display.print(buffer);

}

// Draws the current date at given coordinates on the screen
void Draw::drawDate(int x, int y, bool drawYear) {
    DateTime currentTime = timeManager.getCurrentTime();

        display.setCursor(x, y);
        drawYear ? display.printf("%d.%d.%d", currentTime.dayNumber, currentTime.monthNumber, currentTime.year) : 
                    display.printf("%d.%d", currentTime.dayNumber, currentTime.monthNumber);
}