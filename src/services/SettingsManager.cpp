#include "SettingsManager.h"

SettingsManager settingsManager;

void SettingsManager::init() {
    load();
}

void SettingsManager::newSetting(const char* name, const char* key){
    this->settings.emplace_back(name, key);
};

void SettingsManager::save(){
    if (!preferences.begin("watch", false)) {
        return;
    }

    preferences.putBool("24h", data.use24Hour);
    preferences.putUChar("Style", data.clockStyle);
    preferences.putUChar("Screen", data.clockScreen);
    preferences.putBool("Feedback", data.vibeFeedback);

    preferences.end();
}

void SettingsManager::load(){
    if (!preferences.begin("watch", true)) {
        data = WatchSettings{};
        return;
    }

    data.use24Hour = preferences.getBool("24h", true);
    data.clockStyle = preferences.getUChar("Style", 0);
    data.clockScreen = preferences.getUChar("Screen", 0);
    data.vibeFeedback = preferences.getBool("Feedback", false);

    preferences.end();

    if (data.clockStyle >= 3) {
        data.clockStyle = 0;
    }
}