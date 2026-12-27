#pragma once

#include <Arduino.h>
#include <Preferences.h>
#include "TimeManager.h"

enum class AlarmRepeat : uint8_t {
    Daily = 0,
    Weekly = 1,
    Monthly = 2
};

struct Alarm {
    uint8_t hour = 7;
    uint8_t minute = 0;
    bool enabled = false;
    AlarmRepeat repeat = AlarmRepeat::Daily;
    uint8_t weekday = 1;      // 0 = Sunday ... 6 = Saturday
    uint8_t dayOfMonth = 1;   // 1 ... 31
};

class AlarmManager {
public:
    static constexpr uint8_t MAX_ALARMS = 8;

    void init();
    Alarm& getAlarm(uint8_t index);
    const Alarm& getAlarm(uint8_t index) const;
    void saveAlarm(uint8_t index);

    // Check once after the clock has been refreshed on every wake.
    void checkAlarms(const DateTime& now);
    bool isRinging() const;
    uint8_t getRingingMask() const;
    void dismiss();

private:
    Preferences preferences;
    Alarm alarms[MAX_ALARMS];
    uint32_t lastFiredDate[MAX_ALARMS] = {};
    uint8_t ringingMask = 0;
};

extern AlarmManager alarmManager;
