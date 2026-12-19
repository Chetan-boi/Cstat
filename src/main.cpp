#include <iostream>
#include <ostream>
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/ps/IOPowerSources.h>
#include <string>
#include <optional>
#include <vector>
#include <sys/cdefs.h>

struct BatteryStatus {
  int percent = -1;
  std::string powerSourceState;
  bool isCharging = false;
  int timeTillEmpty = -1;
  int timeTillFull = -1;
};

std::optional<BatteryStatus> getBatteryStatus() {
  CFTypeRef blob = IOPSCopyPowerSourcesInfo();
  CFArrayRef ps = IOPSCopyPowerSourcesList(blob); // Pass one of these to IPOSGetPowerSourceDescription()
  CFIndex CFArrayCount = CFArrayGetCount(ps);
  if (CFArrayCount == 0) {
    std::cerr << "Error: No power sources found" << std::endl;
    return std::nullopt;
  }
  auto ps0 = CFArrayGetValueAtIndex(ps, 0);
  CFDictionaryRef detail = IOPSGetPowerSourceDescription(blob, ps0);
  CFIndex count = CFDictionaryGetCount(detail);

  BatteryStatus batteryStatus = {};
  auto percent = static_cast<CFNumberRef>(
    CFDictionaryGetValue(detail, CFSTR("Current Capacity")) );
  CFNumberGetValue(percent, kCFNumberIntType, &batteryStatus.percent);
  return batteryStatus;
}

int main() {
  auto batteryStatus = getBatteryStatus();
  std::cout << batteryStatus->percent << std::endl;
}
