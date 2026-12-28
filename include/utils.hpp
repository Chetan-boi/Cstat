#pragma once

#include "batteryStatus.hpp"
#include "cpuStats.hpp"
#include "ramInfo.hpp"

#include <iostream>
#include <string>

std::string drawPercentBar(double usage, uint8_t r = 255, uint8_t g = 255, uint8_t b = 255);

std::ostream& operator<<(std::ostream&, CoreType);
std::ostream& operator<<(std::ostream&, const CpuCoreStats&);
std::ostream& operator<<(std::ostream&, const CpuStats&);
std::ostream& operator<<(std::ostream&, const BatteryStatus&);
std::ostream& operator<<(std::ostream&, const RamInfo&);