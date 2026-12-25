#include "batteryStatus.hpp"
#include "cpuStats.hpp"
#include "utils.hpp"

#include <iostream>
#include <ostream>
#include <string>
#include <thread>
#include <vector>

int main() {
  while (true) {
      const BatteryStatus batteryStatus = getBatteryStatus();
      std::cout << batteryStatus << std::endl;
      const CpuStats cpuStats = getCpuStats();
      std::cout << cpuStats << std::endl;
      std::cout << "\033[23A";
      std::this_thread::sleep_for(std::chrono::milliseconds(500));
  }
}
