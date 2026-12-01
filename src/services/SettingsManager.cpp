#include "SettingsManager.h"

void SettingsManager::save(){
    preferences.begin("watch", false);
    preferences.putBool("24h", data.use24Hour);
    preferences.putUChar("Style", data.clockStyle);
    preferences.putUChar("Screen", data.clockScreen);
    preferences.putBool("Disabled", data.vibeFeedback);
    preferences.end();
}

void SettingsManager::load(){
    preferences.begin("watch", true);
    data.use24Hour = preferences.getBool("24h", true);
    data.clockStyle = preferences.getUChar("Style", 0);
    data.clockScreen = preferences.getUChar("Screen", 0);
    data.vibeFeedback = preferences.getBool("Disabled", false);
    preferences.end();
}