#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/ps/IOPowerSources.h>
#include <iostream>
#include <ostream>
#include <string>
#include <sys/cdefs.h>
#include <vector>

struct BatteryStatus {
  int percent = -1;
  std::string powerSourceState;
  bool isCharging = false;
  bool lowPower = false;
  int timeTillEmpty = 0;
  int timeTillFull = 0;
};

std::ostream &operator<<(std::ostream &os, const BatteryStatus &bs) {
  os << "Battery Status\n\n";
  if (bs.powerSourceState == "Battery Power") {
    os << "⬇︎";
  }
  //else what other power states there may be
  if (bs.isCharging) {
    os << " ⚡";
  }

  os << '\t';
  // TODO: Add gradient
  const int filled = (bs.percent + 5) / 10;
  if (bs.lowPower) {
    int r = 255, g = 214, b = 3;
    os << std::format("\033[38;2;{};{};{}m",r,g,b); // Amber -
  }
  for (int i = 0; i < filled; i++) {
    os << "█";
  }
  for (int i = filled; i < 10; i++) {
    os << "░";
  }
  os << "\t" << bs.percent << "%\n";
  if (bs.lowPower) {
    os << "\033[0m"; // Reset Amber -
  }
  if (bs.timeTillEmpty) {
    os << "Time Till Empty: " << bs.timeTillEmpty << " Minutes\n";
  } else {
    os << "Time Till Full: " << bs.timeTillFull << " Minutes\n";
  }
  return os;
}

BatteryStatus getBatteryStatus() {
  const CFTypeRef blob = IOPSCopyPowerSourcesInfo();
  const CFArrayRef ps = IOPSCopyPowerSourcesList(
      blob); // Pass one of these to IPOSGetPowerSourceDescription()
  CFIndex CFArrayCount = CFArrayGetCount(ps);
  if (CFArrayCount == 0) {
    std::cerr << "Error: No power sources found" << std::endl;
    std::exit(1);
  }
  const auto ps0 = CFArrayGetValueAtIndex(ps, 0);
  const CFDictionaryRef detail = IOPSGetPowerSourceDescription(blob, ps0);
  CFShow(detail);
  CFIndex count = CFDictionaryGetCount(detail);

  BatteryStatus batteryStatus = {};

  // Get Percentage
  auto percent = static_cast<CFNumberRef>(
      CFDictionaryGetValue(detail, CFSTR("Current Capacity")));
  CFNumberGetValue(percent, kCFNumberIntType, &batteryStatus.percent);

  // Get Time Till Empty
  auto timeTillEmpty = static_cast<CFNumberRef>(
      CFDictionaryGetValue(detail, CFSTR("Time to Empty")));
  CFNumberGetValue(timeTillEmpty, kCFNumberIntType, &batteryStatus.timeTillEmpty);

  // Get Time Till
  auto timeTillFull = static_cast<CFNumberRef>(
      CFDictionaryGetValue(detail, CFSTR("Time to Full Charge")));
  CFNumberGetValue(timeTillFull, kCFNumberIntType, &batteryStatus.timeTillFull);

  // Get Charging Status
  auto chargingStatus = static_cast<CFBooleanRef>(
      CFDictionaryGetValue(detail, CFSTR("Is Charging")));
  batteryStatus.isCharging = CFBooleanGetValue(chargingStatus);

  // Low Power Mode
  auto lowPower = static_cast<CFBooleanRef>(
      CFDictionaryGetValue(detail, CFSTR("LPM Active")));
  batteryStatus.lowPower = CFBooleanGetValue(lowPower);

  // Get Power Source State
  auto powerSource = static_cast<CFStringRef>(
      CFDictionaryGetValue(detail, CFSTR("Power Source State")));
  char buffer[1000];
  CFStringGetCString(powerSource, buffer, sizeof(buffer),
                     kCFStringEncodingUTF8);
  batteryStatus.powerSourceState = std::string(buffer);
  // std::string buffer1(100, '\0');
  // if (CFStringGetCString(powerSource, buffer1.data(), buffer1.size(),
  // kCFStringEncodingUTF8)) {
  //   buffer1.resize(std::strlen(buffer1.c_str()));
  // }
  //  batteryStatus.powerSourceState = buffer1;
  return batteryStatus;
}

int main() {
  const BatteryStatus batteryStatus = getBatteryStatus();
  std::cout << batteryStatus << std::endl;
}
