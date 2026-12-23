#include "batteryStatus.hpp"

#include <iostream>
#include <ostream>
#include <string>
#include <vector>
#include <iostream>

int main() {
  const BatteryStatus batteryStatus = getBatteryStatus();
  std::cout << batteryStatus << std::endl;
}
