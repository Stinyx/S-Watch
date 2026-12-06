#pragma once

#include <Preferences.h>
#include <vector>

enum class SettingType {
    Bool,
    Choice
};

struct Setting {
    const char* name;
    const char* key;
    SettingType type;

    bool boolValue = false;
    uint8_t choiceValue = 0;

    const char** choices = nullptr;
    uint8_t choiceCount = 0;
};

class SettingsManager {
public:
    std::vector<Setting> settings;

    void init();
    void load();
    void save();

    void newBoolSetting(const char* name, const char* key, bool defaultValue);
    void newChoiceSetting(const char* name, const char* key, uint8_t defaultValue, const char** choices, uint8_t choiceCount);
    void changeSetting(uint8_t index);

    const Setting* getSetting(const char* key) const;
    bool getBoolSetting(const char* key, bool defaultValue = false) const;
    uint8_t getChoiceSetting(const char* key, uint8_t defaultValue = 0) const;

    void setSettingValue(uint8_t index, uint8_t value);

private:
    Preferences preferences;
};

extern SettingsManager settingsManager;