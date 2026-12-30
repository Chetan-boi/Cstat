#include "utils.hpp"
#include "cpuStats.hpp"
#include "batteryStatus.hpp"

#include <iostream>
#include <format>

Color lerpColor(const Color c1, const Color c2, double t) {
    t = std::clamp(t, 0.0, 1.0);
    return {
        .r = static_cast<uint8_t>((1 - t) * c1.r + t * c2.r),
        .g = static_cast<uint8_t>((1 - t) * c1.g + t * c2.g),
        .b = static_cast<uint8_t>((1 - t) * c1.b + t * c2.b)
    };
}

Color getColor(const double usage) {
    const Color green  = {166, 227, 161};
    const Color yellow = {250, 204, 21};
    const Color red    = {239, 68, 68};

    if (usage < 60.0f) return green;
    if (usage < 65.0f) return lerpColor(green, yellow, (usage - 60.0f) / 5.0f);
    return lerpColor(yellow, red, (usage - 65.0f) / 35.0f);
}

// TODO: Add width
[[nodiscard]]std::string drawPercentBar(const double usage,bool colorPercentValue,const Color color) {
    const uint8_t r = color.r;
    const uint8_t g = color.g;
    const uint8_t b = color.b;

    std::string string;
    const int filled = (static_cast<int>(usage) + 5) / 10;
    string += std::format("\033[38;2;{};{};{}m", r, g, b);

    for (int i = 0; i < filled; i++) {
        string += "█";
    }
    for (int i = filled; i < 10; i++) {
        string += "░";
    }
    if (!colorPercentValue) {
        string += std::format("\033[0m {:.2f}%", usage);
    }
    else {
        string += std::format(" {:.2f}%\033[0m", usage);
    }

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
    Color c = getColor(core.usage);
    os << "Core" << core.core_index
              << " [" << core.type << "]: "
              << drawPercentBar(core.usage, true, c);
    return os;
}

std::ostream& operator<<(std::ostream& os, const CpuStats& stats) {
    Color c = getColor(stats.usage);

    os << "Cpu STATS\n\n";
    os << "CPU: " << stats.name << '\n'
       << "Usage: " << drawPercentBar(stats.usage, true, c) << "\033[K\n"
       << "Temp: " << std::format("{:.2f}",stats.temp) << "°C\033[K\n"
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
        os << drawPercentBar(bs.percent,true, Color {.r = 255, .g = 222, .b = 26} );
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