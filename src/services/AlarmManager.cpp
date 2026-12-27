#include "AlarmManager.h"

AlarmManager alarmManager;

static uint32_t dateKey(const DateTime& now) {
    return (uint32_t)now.year * 10000UL
         + (uint32_t)now.monthNumber * 100UL
         + (uint32_t)now.dayNumber;
}

void AlarmManager::init() {
    if (!preferences.begin("alarms", true)) return;

    for (uint8_t i = 0; i < MAX_ALARMS; i++) {
        char key[8];

        snprintf(key, sizeof(key), "hour%u", i);
        alarms[i].hour = preferences.getUChar(key, 7);

        snprintf(key, sizeof(key), "min%u", i);
        alarms[i].minute = preferences.getUChar(key, 0);

        snprintf(key, sizeof(key), "en%u", i);
        alarms[i].enabled = preferences.getBool(key, false);

        snprintf(key, sizeof(key), "rep%u", i);
        alarms[i].repeat = (AlarmRepeat)preferences.getUChar(key, 0);

        snprintf(key, sizeof(key), "day%u", i);
        alarms[i].weekday = preferences.getUChar(key, 1);

        snprintf(key, sizeof(key), "dom%u", i);
        alarms[i].dayOfMonth = preferences.getUChar(key, 1);

        snprintf(key, sizeof(key), "last%u", i);
        lastFiredDate[i] = preferences.getUInt(key, 0);

        if (alarms[i].hour > 23) alarms[i].hour = 7;
        if (alarms[i].minute > 59) alarms[i].minute = 0;
        if ((uint8_t)alarms[i].repeat > 2) alarms[i].repeat = AlarmRepeat::Daily;
        if (alarms[i].weekday > 6) alarms[i].weekday = 1;
        if (alarms[i].dayOfMonth < 1 || alarms[i].dayOfMonth > 31) alarms[i].dayOfMonth = 1;
    }

    preferences.end();
}

Alarm& AlarmManager::getAlarm(uint8_t index) {
    return alarms[index < MAX_ALARMS ? index : 0];
}

const Alarm& AlarmManager::getAlarm(uint8_t index) const {
    return alarms[index < MAX_ALARMS ? index : 0];
}

void AlarmManager::saveAlarm(uint8_t index) {
    if (index >= MAX_ALARMS) return;

    if (!preferences.begin("alarms", false)) return;

    char key[8];

    snprintf(key, sizeof(key), "hour%u", index);
    preferences.putUChar(key, alarms[index].hour);

    snprintf(key, sizeof(key), "min%u", index);
    preferences.putUChar(key, alarms[index].minute);

    snprintf(key, sizeof(key), "en%u", index);
    preferences.putBool(key, alarms[index].enabled);

    snprintf(key, sizeof(key), "rep%u", index);
    preferences.putUChar(key, (uint8_t)alarms[index].repeat);

    snprintf(key, sizeof(key), "day%u", index);
    preferences.putUChar(key, alarms[index].weekday);

    snprintf(key, sizeof(key), "dom%u", index);
    preferences.putUChar(key, alarms[index].dayOfMonth);

    preferences.end();
}

void AlarmManager::checkAlarms(const DateTime& now) {
    if (now.year < 2020 || now.monthNumber < 1 || now.monthNumber > 12 ||
        now.dayNumber < 1 || now.dayNumber > 31 ||
        now.hour < 0 || now.hour > 23 || now.minute < 0 || now.minute > 59) {
        return;
    }

    const uint32_t today = dateKey(now);

    for (uint8_t i = 0; i < MAX_ALARMS; i++) {
        const Alarm& alarm = alarms[i];

        if (!alarm.enabled || lastFiredDate[i] == today) continue;
        if (now.hour != alarm.hour || now.minute != alarm.minute) continue;

        bool dayMatches = false;

        switch (alarm.repeat) {
            case AlarmRepeat::Daily:
                dayMatches = true;
                break;

            case AlarmRepeat::Weekly:
                dayMatches = (now.weekday == alarm.weekday);
                break;

            case AlarmRepeat::Monthly:
                dayMatches = (now.dayNumber == alarm.dayOfMonth);
                break;
        }

        if (!dayMatches) continue;

        lastFiredDate[i] = today;
        ringingMask |= (1U << i);

        if (preferences.begin("alarms", false)) {
            char key[8];
            snprintf(key, sizeof(key), "last%u", i);
            preferences.putUInt(key, today);
            preferences.end();
        }
    }
}

bool AlarmManager::isRinging() const {
    return ringingMask != 0;
}

uint8_t AlarmManager::getRingingMask() const {
    return ringingMask;
}

void AlarmManager::dismiss() {
    ringingMask = 0;
}
