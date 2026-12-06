#include "SettingsManager.h"
#include <cstring>

SettingsManager settingsManager;

// Keep these arrays alive for as long as the settings exist.
const char* timeFormats[] = {"24 Hour", "12 Hour"};
const char* clockStyleNames[] = {"Digital", "Minimal", "Analog"};

void SettingsManager::init() {
    settings.clear();

    newBoolSetting("Auto Sync", "autoSync", true);
    newChoiceSetting("Time Format", "timeFormat", 0, timeFormats, 2);
    newChoiceSetting("Clock Style", "clockStyle", 0, clockStyleNames, 3);

    load();
}

void SettingsManager::newBoolSetting(const char* name, const char* key, bool defaultValue){
    Setting setting;

    setting.name = name;
    setting.key = key;
    setting.type = SettingType::Bool;
    setting.boolValue = defaultValue;

    settings.push_back(setting);
}

void SettingsManager::newChoiceSetting(const char* name, const char* key, uint8_t defaultValue, const char** choices,uint8_t choiceCount){
    Setting setting;

    setting.name = name;
    setting.key = key;
    setting.type = SettingType::Choice;
    setting.choiceValue = defaultValue;
    setting.choices = choices;
    setting.choiceCount = choiceCount;

    settings.push_back(setting);
}

void SettingsManager::changeSetting(uint8_t index) {
    if (index >= settings.size()) return;

    Setting& setting = settings[index];

    if (setting.type == SettingType::Bool) {
        setting.boolValue = !setting.boolValue;
    }

    else if (setting.type == SettingType::Choice) {
        if (setting.choiceCount == 0) return;

        setting.choiceValue =
            (setting.choiceValue + 1) % setting.choiceCount;
    }

    save();
}

void SettingsManager::setSettingValue(uint8_t index, uint8_t value) {
    if (index >= settings.size()) return;

    Setting& setting = settings[index];

    if (setting.type == SettingType::Bool) {
        setting.boolValue = (value != 0);
    }
    else if (setting.type == SettingType::Choice) {
        if (value >= setting.choiceCount) return;

        setting.choiceValue = value;
    }

    save();
}

const Setting* SettingsManager::getSetting(const char* key) const {
    for (const Setting& setting : settings) {
        if (strcmp(setting.key, key) == 0) {
            return &setting;
        }
    }

    return nullptr;
}

bool SettingsManager::getBoolSetting(const char* key, bool defaultValue) const {
    const Setting* setting = getSetting(key);

    if (!setting || setting->type != SettingType::Bool) {
        return defaultValue;
    }

    return setting->boolValue;
}

uint8_t SettingsManager::getChoiceSetting(const char* key, uint8_t defaultValue) const {
    const Setting* setting = getSetting(key);

    if (!setting || setting->type != SettingType::Choice) {
        return defaultValue;
    }

    return setting->choiceValue;
}

void SettingsManager::save() {
    if (!preferences.begin("watch", false)) return;

    for (Setting& setting : settings) {
        if (setting.type == SettingType::Bool) {
            preferences.putBool(setting.key, setting.boolValue);
        }

        else {
            preferences.putUChar(setting.key, setting.choiceValue);
        }
    }

    preferences.end();
}

void SettingsManager::load() {
    if (!preferences.begin("watch", true)) return;

    for (Setting& setting : settings) {
        if (setting.type == SettingType::Bool) {
            setting.boolValue =
                preferences.getBool(setting.key, setting.boolValue);
        }

        else {
            setting.choiceValue =
                preferences.getUChar(setting.key, setting.choiceValue);

            if (setting.choiceValue >= setting.choiceCount) {
                setting.choiceValue = 0;
            }
        }
    }

    preferences.end();
}