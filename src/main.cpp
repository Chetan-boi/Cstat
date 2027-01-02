#include "batteryStatus.hpp"
#include "cpuStats.hpp"
#include "utils.hpp"

#include <iostream>
#include <ostream>
#include <string>
#include <thread>

int main() {
  // TODO: Const stuff outside while true loop
  // TODO: Replace with TUI
  std::cout << "\033[?25l";
  std::cout << "\033[2J"; // clear the screen once
  while (true) {
    std::cout << "\033[H"; // back to the top left, draw over the old frame
    const BatteryStatus batteryStatus = getBatteryStatus();
    std::cout << batteryStatus << std::endl;
    const CpuStats cpuStats = getCpuStats();
    std::cout << cpuStats << std::endl;
    const RamInfo ramInfo = getRamInfo();
    std::cout << ramInfo << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
  }
  std::cout << "\033[?25h";
}
