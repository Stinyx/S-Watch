#pragma once

#include <Arduino.h>
#include <Preferences.h>
#include <vector>

#include "services/TimeManager.h"

enum class AlarmRepeat : uint8_t {
    Daily = 0,
    Weekly = 1,
    Monthly = 2,
    Once = 3
};

struct Alarm {
    uint8_t hour = 7;
    uint8_t minute = 0;
    bool enabled = true;

    // Once is the default for newly created alarms.
    AlarmRepeat repeat = AlarmRepeat::Once;

    // Sunday = 0, Monday = 1, ... Saturday = 6
    uint8_t weekday = 1;

    // Day of month: 1-31
    uint8_t dayOfMonth = 1;
};

class AlarmManager {
public:
    static constexpr uint8_t MAX_ALARMS = 16;

    void init();
    void save();

    std::vector<Alarm>& getAlarms();
    const std::vector<Alarm>& getAlarms() const;

    Alarm& getAlarm(uint8_t index);

    void addAlarm();
    void deleteAlarm(uint8_t index);

    void checkAlarms(const DateTime& now);

    bool isRinging() const;
    void dismiss();

    uint8_t getRingingHour() const;
    uint8_t getRingingMinute() const;

private:
    Preferences preferences;

    std::vector<Alarm> alarms;
    std::vector<uint32_t> lastFiredDates;

    bool ringing = false;

    uint8_t ringingHour = 0;
    uint8_t ringingMinute = 0;
};

extern AlarmManager alarmManager;