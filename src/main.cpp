#include <iostream>
#include <ostream>
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/ps/IOPowerSources.h>
#include <string>
#include <vector>
#include <sys/cdefs.h>

typedef struct BatteryStatus {
  int percent = -1;
  std::string status;
  int timeTillEmpty = -1;
} BatteryStatus;

//BatteryStatus getBatteryStatus() {}

int main() {
  std::cout << "Hello, World!" << std::endl;
  CFTypeRef blob = IOPSCopyPowerSourcesInfo();
  CFArrayRef ps = IOPSCopyPowerSourcesList(blob); // Pass one of these to IPOSGetPowerSourceDescription()
  CFIndex CFArrayCount = CFArrayGetCount(ps);
  if (CFArrayCount == 0) {
    std::cerr << "Error: No power sources found" << std::endl;
    return 1;
  }
  auto ps0 = CFArrayGetValueAtIndex(ps, 0);
  CFDictionaryRef detail = IOPSGetPowerSourceDescription(blob, ps0);
  CFIndex count = CFDictionaryGetCount(detail);
  CFShow(detail);

  //std::vector<const void*> keys(count);
  //std::vector<const void*> values(count);

  //CFDictionaryGetKeysAndValues(detail, keys.data(), values.data());

  //for (int i = 0; i < count; i++) {
  //  CFStringRef key = static_cast<CFStringRef>(key[i]);
  //  CFStringRef value = static_cast<CFStringRef>(value[i]);
  //  std::cout << key << " " << value << std::endl;
  //}
}
