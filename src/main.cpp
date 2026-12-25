#include "batteryStatus.hpp"
#include "cpuStats.hpp"
#include "utils.hpp"

#include <iostream>
#include <ostream>
#include <string>
#include <thread>
#include <vector>

int main() {
  std::cout << "\033[2J"; // clear the screen once
  while (true) {
      std::cout << "\033[H"; // back to the top left, draw over the old frame
      const BatteryStatus batteryStatus = getBatteryStatus();
      std::cout << batteryStatus << std::endl;
      const CpuStats cpuStats = getCpuStats();
      std::cout << cpuStats << std::endl;
      std::this_thread::sleep_for(std::chrono::milliseconds(500));
  }
}
