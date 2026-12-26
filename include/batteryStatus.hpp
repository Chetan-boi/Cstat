#pragma once

#include <ostream>
#include <string>

struct BatteryStatus {
  int percent = -1;
  std::string powerSourceState;
  bool isCharging = false;
  bool lowPower = false;
  int timeTillEmpty = 0;
  int timeTillFull = 0;
};

BatteryStatus getBatteryStatus();
