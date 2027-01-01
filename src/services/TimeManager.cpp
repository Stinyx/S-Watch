#include "TimeManager.h"
#include "config/WifiCredentials.h"
#include <WiFi.h>
#include "esp_bt.h"

// Returns the current date and time via NTP through a WIFI connection
//
// Return value: DateTime time
DateTime TimeManager::getDateTime() const{
  DateTime time;

  WiFi.begin(HWIFISSID, HWIFIPSWD);

  unsigned long startAttempt = millis();

  while (WiFi.status() != WL_CONNECTED &&
        millis() - startAttempt < 10000) {
      delay(500);
  }

  if (WiFi.status() != WL_CONNECTED) {

      WiFi.disconnect(true);
      WiFi.mode(WIFI_OFF);

      // Return a zero-initialized DateTime.
      time = {};
      return time;
  }

  configTzTime(this->timeZone, this->ntpServer);

  struct tm timeinfo;

  if (!getLocalTime(&timeinfo, 15000)) {

    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);

    time = {};
    return time;
  }
  
  Serial.println(&timeinfo, "%d.%m.%Y %H:%M:%S");

  time.hour = timeinfo.tm_hour;
  time.minute = timeinfo.tm_min;
  time.second = timeinfo.tm_sec;
  time.dayNumber = timeinfo.tm_mday;
  time.dayText = "IDK";
  time.year = timeinfo.tm_year + 1900;
  time.monthNumber = timeinfo.tm_mon + 1;
  time.monthText = "IDK";
  time.weekday = timeinfo.tm_wday;

  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  return time;
};

// Getter for the current time
DateTime TimeManager::getCurrentTime() const{
  return currentTime;
};

// Initialises the time if possible at first boot
void TimeManager::init() {
    setenv("TZ", timeZone, 1);
    tzset();

    currentTime = getDateTime();
}

// Updates and fetches the curent time through RTC
void TimeManager::update() {
    setenv("TZ", timeZone, 1);
    tzset();

    struct tm timeinfo = {};

    if (!getLocalTime(&timeinfo, 1000)) {
        return;
    }

    currentTime.hour = timeinfo.tm_hour;
    currentTime.minute = timeinfo.tm_min;
    currentTime.second = timeinfo.tm_sec;
    currentTime.dayNumber = timeinfo.tm_mday;
    currentTime.year = timeinfo.tm_year + 1900;
    currentTime.monthNumber = timeinfo.tm_mon + 1;
    currentTime.weekday = timeinfo.tm_wday;
}

// Disables WIFI and Bluetooth connection
void TimeManager::disableRadios() {
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);

    btStop();
}

extern TimeManager timeManager;






