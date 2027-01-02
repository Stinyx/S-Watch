#pragma once

#include "services/PowerManager.h"
#include "services/TimeManager.h"

class Draw {
public:
    void drawImage(const unsigned char* image);
    void drawTime(int x, int y, int style = 1);
    void drawTime(int x, int y, int hour, int minute, int style = 1);
    void drawBattery(const BatteryInfo& battery, int x, int y, bool drawVolts = true, bool drawUSB = true);
    void drawDate(int x, int y, bool drawYear = true);  
    void drawText(const char *text, int x, int y);
    void fill(int x, int y, int w, int h);
    void setPartial(int x, int y, int w, int h);
    void drawTimeEditor(int x, int y, int hour, int minute, int selectedDigit);
    void drawStopwatchTime(int x, int y, int minutes, int seconds);


private:
    void drawDigit(int x, int y, int digit, int style);
};

extern Draw drawing;