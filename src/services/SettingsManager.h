#pragma once
#include <Preferences.h>
#include <vector>

enum SettingType{

};

struct Setting{
    const char* name;
    const char* key;

};

void newSetting(){

};

/*
struct WatchSettings{
   bool use24Hour = true;
   uint8_t clockStyle = 0;
   uint8_t clockScreen = 0;
   bool vibeFeedback = false;
};
*/

class SettingsManager{
    public:
        std::vector<Setting> settings;

        void load();
        void save();
        void init();
        void newSetting(const char* name, const char* key);
    private:
        Preferences preferences;
};

extern SettingsManager settingsManager;
