#include "utils.hpp"
#include "cpuStats.hpp"
#include "batteryStatus.hpp"

#include <cstdint>
#include <iostream>
#include <format>


std::string drawPercentBar(const double usage, uint8_t r, uint8_t g, uint8_t b) {
    std::string string;
    const int filled = (static_cast<int>(usage) + 5) / 10;
    string += std::format("\033[38;2;{};{};{}m", r, g, b);

    for (int i = 0; i < filled; i++) {
        string += "█";
    }
    for (int i = filled; i < 10; i++) {
        string += "░";
    }
    string += std::format(" {:.2f}%\033[0m", usage);
    return string;
}

std::ostream& operator<<(std::ostream& os, const CoreType type) {
    switch (type) {
        case CoreType::Performance:
            os << std::format("\033[38;2;{};{};{}m",180,130,225);
            os << "P";
            break;
        case CoreType::Efficiency:
            os << std::format("\033[38;2;{};{};{}m",94,210,190);
            os << "E";
            break;
        default:
            os << std::format("\033[38;2;{};{};{}m",130,130,130);
            os << "?";
            break;
    }
    os << "\033[0m";
    return os;
}

std::ostream& operator<<(std::ostream& os, const CpuCoreStats& core) {
    return os << "Core" << core.core_index
              << " [" << core.type << "]: "
              << drawPercentBar(core.usage);
}

std::ostream& operator<<(std::ostream& os, const CpuStats& stats) {
    os << "Cpu STATS\n\n";
    os << "CPU: " << stats.name << '\n'
       << "Usage: " << drawPercentBar(stats.usage) << "\033[K\nTemp: " << std::format("{:.2f}",stats.temp) << "°C\033[K\n"
       << "Load Avg: " << stats.load_average[0] << ", "
       << stats.load_average[1] << ", "
       << stats.load_average[2] << "\033[K\n"
       << "Cores (" << stats.core_count << "):\n";

    for (const CpuCoreStats& core : stats.cores) {
        os << "  " << core << "\033[K\n"; // \033[K clears leftovers from the old frame
    }
    return os;
}


std::ostream &operator<<(std::ostream &os, const BatteryStatus &bs) {
    os << "Battery Status\n\n";
    if (bs.powerSourceState == "Battery Power") {
        os << "⬇︎";
    }
    // else what other power states there may be
    if (bs.isCharging) {
        os << " ⚡";
    }

    os << '\t';

    // TODO: Add gradient
    if (bs.lowPower) {
        os << drawPercentBar(bs.percent, 255, 222, 26);
    }
    else {
        os << drawPercentBar(bs.percent);
    }
    os << "\033[K\n";
    if (bs.timeTillEmpty) {
        os << "Time Till Empty: " << bs.timeTillEmpty << " Minutes\033[K\n";
    } else {
        os << "Time Till Full: " << bs.timeTillFull << " Minutes\033[K\n";
    }
    return os;
}