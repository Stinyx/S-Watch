#include "app/App.h"
#include "graphics/Draw.h"
#include "screens/Screens.h"
#include "soc/rtc.h"

#include "services/TimeManager.h"
#include "services/PowerManager.h"
#include "services/ScreenManager.h"
#include "services/SettingsManager.h"
#include "services/AlarmManager.h"

#include "hardware/Button.h"
#include "hardware/Display.h"

// Graphics
Draw drawing;

// Hardware
Display displayController;
Button buttons;

// Managers/Services
ScreenManager screenManager;
PowerManager powerManager;
TimeManager timeManager;

// Screens
ClockScreen clockScreen;
InitialisingScreen initialisingScreen;
MainMenuScreen mainMenuScreen;
InfoScreen infoScreen;
SettingsScreen settingsScreen;
SettingChangeScreen settingChangeScreen;
StopwatchScreen stopwatchScreen;

// Timeouts
static unsigned long lastStopwatchUpdate = 0;
static unsigned long lastActivity = 0;
static constexpr unsigned long MENU_TIMEOUT = 15000;

static void handleButtonInput(Input input) {
    if (input == Input::None) return;

    lastActivity = millis();
    screenManager.handleInput(input);
}

// Start the firmware
void App::begin() {

    // Initialise needed parts of firmware
    settingsManager.init();
    alarmManager.init();
    displayController.init();
    powerManager.init();
    buttons.init();

    const esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();

    // Cold boot, shows logo and fetches time from NTP if possible
    if (cause == ESP_SLEEP_WAKEUP_UNDEFINED) {
        display.setFullWindow();
        display.firstPage();
        do {
            initialisingScreen.draw();
        } while (display.nextPage());

        timeManager.init();

        display.setFullWindow();
        display.firstPage();
        do {
            display.fillScreen(GxEPD_WHITE);
        } while (display.nextPage());
    } else {
        timeManager.update();
    }

    // Sets the initial screen as clockScreen
    lastActivity = millis();
    screenManager.setWatchFace(clockScreen);
    screenManager.setInitialScreen(clockScreen);

    // Check alarms after refreshing the clock on every wake
    alarmManager.checkAlarms(timeManager.getCurrentTime());

    // If there is an alarm, set the screen to alarmRinging
    if (alarmManager.isRinging()) {
        alarmRingingScreen.setReturnScreen(clockScreen);
        screenManager.setScreen(alarmRingingScreen);
        return;
    }

    // Wakeup cause logic for external buttons and wakeup from deepsleep timer
    switch (cause) {
        case ESP_SLEEP_WAKEUP_EXT1:
            handleButtonInput(buttons.getWakeupInput());
            break;
        case ESP_SLEEP_WAKEUP_TIMER:
            screenManager.update();
            break;
        default:
            screenManager.draw();
            break;
    }
}

// Update some parts of firmware
void App::update() {
    timeManager.update();
    alarmManager.checkAlarms(timeManager.getCurrentTime());

    // If not on the alarm ringing screen then update the screen
    if (!alarmManager.isRinging()) {
        screenManager.update();
        return;
    }

    // If on the alarm ringing screen, pass any further screen updates
    if (screenManager.isActive(alarmRingingScreen)) {
        return;
    }

    Screen* previousScreen = screenManager.getActiveScreen();
    Screen& returnScreen = previousScreen ? *previousScreen : clockScreen;

    alarmRingingScreen.setReturnScreen(returnScreen);
    screenManager.setScreen(alarmRingingScreen);
}

// Deep sleep for the clockscreen
void App::sleepUntilNextMinute() {

    // Disable unneeded parts for battery saving
    display.hibernate();
    timeManager.disableRadios();
    buttons.enableWakeup();

    // Get current time and seconds to sleep for (1 minute)
    struct tm timeinfo = {};
    int secondsToSleep = 60;

    if (getLocalTime(&timeinfo, 1000)) {
        secondsToSleep = 60 - timeinfo.tm_sec;

        if (secondsToSleep <= 0 || secondsToSleep > 60) {
            secondsToSleep = 60;
        }
    }

    esp_sleep_enable_timer_wakeup(
        (uint64_t)secondsToSleep * 1000000ULL
    );

    esp_deep_sleep_start();
}

// Firmware loop instead of periodic deepsleep for better menu button responsiveness
void App::loop() {
    Input input = buttons.readInput();

    // Read given input and act accordingly
    if (input != Input::None) {
        handleButtonInput(input);
    }

    // If on the watchface then pass further checks and go into deepsleep
    if (screenManager.isOnWatchFace()) {
        sleepUntilNextMinute();
        return;
    }

    // Stopwatch check to update time every second
    if (screenManager.isActive(stopwatchScreen)) {
        if (millis() - lastStopwatchUpdate >= 1000) {
            lastStopwatchUpdate += 1000;
            stopwatchScreen.update();
        }
    } else {
        lastStopwatchUpdate = millis();
    }

    // Never automatically leave the alarm or stopwatch screen.
    if (alarmManager.isRinging() || screenManager.isActive(stopwatchScreen)) {
        return;
    }

    // Return to the clockscreen after the set timeout
    if (millis() - lastActivity >= MENU_TIMEOUT) {
        screenManager.setScreen(clockScreen);
    }
}