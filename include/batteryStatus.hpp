#pragma once

#include <string>
#include <ostream>

struct BatteryStatus {
    int percent = -1;
    std::string powerSourceState;
    bool isCharging = false;
    bool lowPower = false;
    int timeTillEmpty = 0;
    int timeTillFull = 0;
};

std::ostream &operator<<(std::ostream&, const BatteryStatus&);
BatteryStatus getBatteryStatus();