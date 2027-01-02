#include "StopwatchScreen.h"

#include "graphics/Draw.h"
#include "hardware/Display.h"
#include "services/ScreenManager.h"
#include "screens/Screens.h"

#include <Arduino.h>

void StopwatchScreen::enter() {
    running = false;
    startMillis = 0;
    elapsedBeforeStart = 0;
    lastDrawnSecond = 0;
}

unsigned long StopwatchScreen::getElapsedSeconds() const {
    unsigned long elapsed = elapsedBeforeStart;

    if (running) {
        elapsed += millis() - startMillis;
    }

    return elapsed / 1000UL;
}

// Full redraw happens ONLY when entering the stopwatch.
void StopwatchScreen::draw() {
    display.setFullWindow();
    display.firstPage();

    do {
        drawing.fill(FULLSCREEN);

        drawing.drawText("STOPWATCH", 10, 25);

        unsigned long totalSeconds = getElapsedSeconds();

        int minutes = (totalSeconds / 60UL) % 100UL;
        int seconds = totalSeconds % 60UL;

        drawing.drawStopwatchTime(13, 50, minutes, seconds);

        drawing.drawText(
            running ? "RUNNING" : "PAUSED",
            10,
            150
        );

        drawing.drawText("SELECT: START/PAUSE", 10, 175);
        drawing.drawText("UP: RESET   BACK: MENU", 10, 195);

    } while (display.nextPage());

    lastDrawnSecond = getElapsedSeconds();
}

void StopwatchScreen::update() {
    if (!running) return;

    unsigned long totalSeconds = getElapsedSeconds();

    if (totalSeconds == lastDrawnSecond) return;

    drawTimePartial();
    lastDrawnSecond = totalSeconds;
}

void StopwatchScreen::drawTimePartial() {
    unsigned long totalSeconds = getElapsedSeconds();

    int minutes = (totalSeconds / 60UL) % 100UL;
    int seconds = totalSeconds % 60UL;

    // Only the MM:SS display area.
    drawing.setPartial(10, 45, 180, 80);

    display.firstPage();

    do {
        drawing.fill(10, 45, 180, 80);
        drawing.drawStopwatchTime(13, 50, minutes, seconds);

    } while (display.nextPage());
}

// Refresh ONLY the status text.
void StopwatchScreen::drawStatusPartial() {
    drawing.setPartial(5, 135, 190, 30);

    display.firstPage();

    do {
        drawing.fill(5, 135, 190, 30);

        drawing.drawText(
            running ? "RUNNING" : "PAUSED",
            10,
            150
        );

    } while (display.nextPage());
}

void StopwatchScreen::handleInput(Input input) {
    switch (input) {

        case Input::Select:
            if (running) {
                elapsedBeforeStart += millis() - startMillis;
                running = false;
            } else {
                startMillis = millis();
                running = true;
            }

            drawStatusPartial();
            break;

        case Input::Up:
            elapsedBeforeStart = 0;

            if (running) {
                startMillis = millis();
            }

            drawTimePartial();
            lastDrawnSecond = 0;
            break;

        case Input::Back:
            screenManager.setScreen(mainMenuScreen);
            break;

        default:
            break;
    }
}