#pragma once

#include <Arduino.h>
#include <Preferences.h>
#include <vector>

#include "services/TimeManager.h"

enum class AlarmRepeat : uint8_t {
    Daily = 0,
    Weekly = 1,
    Monthly = 2
};

struct Alarm {
    uint8_t hour = 7;
    uint8_t minute = 0;
    bool enabled = true;

    AlarmRepeat repeat = AlarmRepeat::Daily;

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

private:
    Preferences preferences;

    std::vector<Alarm> alarms;
    std::vector<uint32_t> lastFiredDates;

    bool ringing = false;
};

extern AlarmManager alarmManager;
