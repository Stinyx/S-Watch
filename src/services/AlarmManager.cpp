#include "AlarmManager.h"

#include <cstdio>

AlarmManager alarmManager;

void AlarmManager::init() {
    alarms.clear();
    lastFiredDates.clear();

    ringing = false;

    preferences.begin("alarms", false);

    uint8_t count = preferences.getUChar("count", 0);

    if (count > MAX_ALARMS) {
        count = MAX_ALARMS;
    }

    for (uint8_t i = 0; i < count; i++) {
        char key[12];
        Alarm alarm;

        snprintf(key, sizeof(key), "h%u", i);
        alarm.hour = preferences.getUChar(key, 7);

        snprintf(key, sizeof(key), "m%u", i);
        alarm.minute = preferences.getUChar(key, 0);

        snprintf(key, sizeof(key), "e%u", i);
        alarm.enabled = preferences.getBool(key, true);

        snprintf(key, sizeof(key), "r%u", i);
        alarm.repeat = static_cast<AlarmRepeat>(
            preferences.getUChar(key, 0)
        );

        snprintf(key, sizeof(key), "w%u", i);
        alarm.weekday = preferences.getUChar(key, 1);

        snprintf(key, sizeof(key), "d%u", i);
        alarm.dayOfMonth = preferences.getUChar(key, 1);

        snprintf(key, sizeof(key), "f%u", i);
        uint32_t lastFired = preferences.getUInt(key, 0);

        alarms.push_back(alarm);
        lastFiredDates.push_back(lastFired);
    }

    preferences.end();
}

void AlarmManager::save() {
    preferences.begin("alarms", false);

    preferences.putUChar("count", alarms.size());

    for (uint8_t i = 0; i < alarms.size(); i++) {
        char key[12];

        snprintf(key, sizeof(key), "h%u", i);
        preferences.putUChar(key, alarms[i].hour);

        snprintf(key, sizeof(key), "m%u", i);
        preferences.putUChar(key, alarms[i].minute);

        snprintf(key, sizeof(key), "e%u", i);
        preferences.putBool(key, alarms[i].enabled);

        snprintf(key, sizeof(key), "r%u", i);
        preferences.putUChar(
            key,
            static_cast<uint8_t>(alarms[i].repeat)
        );

        snprintf(key, sizeof(key), "w%u", i);
        preferences.putUChar(key, alarms[i].weekday);

        snprintf(key, sizeof(key), "d%u", i);
        preferences.putUChar(key, alarms[i].dayOfMonth);

        snprintf(key, sizeof(key), "f%u", i);
        preferences.putUInt(key, lastFiredDates[i]);
    }

    preferences.end();
}

std::vector<Alarm>& AlarmManager::getAlarms() {
    return alarms;
}

const std::vector<Alarm>& AlarmManager::getAlarms() const {
    return alarms;
}

Alarm& AlarmManager::getAlarm(uint8_t index) {
    return alarms[index];
}

void AlarmManager::addAlarm() {
    if (alarms.size() >= MAX_ALARMS) {
        return;
    }

    Alarm alarm;
    alarm.repeat = AlarmRepeat::Once;

    alarms.push_back(alarm);
    lastFiredDates.push_back(0);

    // Do not save yet. The editor saves when the user leaves it.
}

void AlarmManager::deleteAlarm(uint8_t index) {
    if (index >= alarms.size()) {
        return;
    }

    alarms.erase(alarms.begin() + index);
    lastFiredDates.erase(lastFiredDates.begin() + index);

    save();
}

void AlarmManager::checkAlarms(const DateTime& now) {
    uint32_t today =
        (uint32_t)now.year * 10000UL +
        (uint32_t)now.monthNumber * 100UL +
        (uint32_t)now.dayNumber;

    bool changed = false;

    uint8_t i = 0;

    while (i < alarms.size()) {
        Alarm& alarm = alarms[i];

        if (!alarm.enabled ||
            alarm.hour != now.hour ||
            alarm.minute != now.minute) {
            i++;
            continue;
        }

        bool repeatMatches = false;

        switch (alarm.repeat) {
            case AlarmRepeat::Once:
                repeatMatches = true;
                break;

            case AlarmRepeat::Daily:
                repeatMatches = true;
                break;

            case AlarmRepeat::Weekly:
                repeatMatches = alarm.weekday == now.weekday;
                break;

            case AlarmRepeat::Monthly:
                repeatMatches = alarm.dayOfMonth == now.dayNumber;
                break;
        }

        if (!repeatMatches || lastFiredDates[i] == today) {
            i++;
            continue;
        }

        ringing = true;
        ringingHour = alarm.hour;
        ringingMinute = alarm.minute;

        if (alarm.repeat == AlarmRepeat::Once) {
            // One-time alarms are removed immediately after triggering.
            alarms.erase(alarms.begin() + i);
            lastFiredDates.erase(lastFiredDates.begin() + i);

            changed = true;

            // Do not increment i: the next alarm has moved into this slot.
        } else {
            lastFiredDates[i] = today;
            changed = true;
            i++;
        }
    }

    if (changed) {
        save();
    }
}

bool AlarmManager::isRinging() const {
    return ringing;
}

void AlarmManager::dismiss() {
    ringing = false;
}

uint8_t AlarmManager::getRingingHour() const {
    return ringingHour;
}

uint8_t AlarmManager::getRingingMinute() const {
    return ringingMinute;
}