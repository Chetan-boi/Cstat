#pragma once

#include "batteryStatus.hpp"
#include "cpuStats.hpp"
#include "ramInfo.hpp"

#include <iostream>
#include <string>

struct Color {
    uint8_t r, g, b;
};

std::string drawPercentBar(double usage, bool colorPercentValue = false, Color color = {255, 255, 255});

std::ostream& operator<<(std::ostream&, CoreType);
std::ostream& operator<<(std::ostream&, const CpuCoreStats&);
std::ostream& operator<<(std::ostream&, const CpuStats&);
std::ostream& operator<<(std::ostream&, const BatteryStatus&);
std::ostream& operator<<(std::ostream&, const RamInfo&);