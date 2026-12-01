#pragma once
#include <Preferences.h>

struct WatchSettings{
   bool use24Hour = true;
   uint8_t clockStyle = 0;
   uint8_t clockScreen = 0;
   bool vibeFeedback = false;
};

class SettingsManager{
    public:
        WatchSettings data;

        void load();
        void save();
        void init();
    private:
        Preferences preferences;
};

extern SettingsManager settingsManager;
