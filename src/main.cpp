#include "batteryStatus.hpp"
#include "cpuStats.hpp"

#include <iostream>
#include <ostream>
#include <string>
#include <vector>

int main() {
  //const BatteryStatus batteryStatus = getBatteryStatus();
  //std::cout << batteryStatus << std::endl;
  const CpuStats cpuStats = getCpuStats();
  std::cout << cpuStats << std::endl;
}
