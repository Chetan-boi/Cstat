#include "cpuStats.hpp"

#include <iostream>
#include <mach/mach.h>
#include <sys/sysctl.h>

/*
 *
 * struct CpuCoreStats {
     * size_t core_index;
     * CoreType type;
     * double usage{}; // in %
     * //double temp_c{};
 * };
 * 
 * struct CpuStats {
     * std::string name;
     * double usage{}; // in %
     * double temp_c{};
     * std::array<double, 3> load_average{};
     * std::vector<CpuCoreStats> cores;
 * };
*/

static std::ostream& operator<<(std::ostream& os, const CoreType type) {
    switch (type) {
        case CoreType::Performance: return os << "P";
        case CoreType::Efficiency:  return os << "E";
        default:                    return os << "?";
    }
}

std::ostream& operator<<(std::ostream& os, const CpuCoreStats& core) {
    return os << "Core" << core.core_index
              << " [" << core.type << "]: "
              << core.usage << "%";
}

std::ostream& operator<<(std::ostream& os, const CpuStats& stats) {
    os << "Cpu STATS\n\n";
    os << "CPU: " << stats.name << '\n'
       << "Usage: " << stats.usage << "% | Temp: " << stats.temp_c << "°C\n"
       << "Load Avg: " << stats.load_average[0] << ", "
       << stats.load_average[1] << ", "
       << stats.load_average[2] << '\n'
       << "Cores (" << stats.cores.size() << "):\n";

    for (const CpuCoreStats& core : stats.cores) {
        os << "  " << core << '\n';
    }
    return os;
}


CpuStats getCpuStats() {
    CpuStats stats = {};

    // CPU get name
    size_t size = 1024;
    if (sysctlbyname("machdep.cpu.brand_string", stats.name.data(), &size, nullptr, 0)) {
        std::cerr << "Invalid Key : machdep.cpu.brand_string";
        exit(1);
    }
    stats.name.resize(size-1);

    // get Core count
    //if (sysctlbyname("hw.logicalcpu_max",nullptr,&size,nullptr,0)) {
    //    std::cerr << "Invalid Key : hw.logicalcpu_max";
    //    exit(1);
    //}
    //std::cout << size;

    // core stuff
    //natural_t coreCount;
    //processor_info_array_t coreTemp;
    //mach_msg_type_number_t info_count;

    //host_processor_info(mach_host_self(), PROCESSOR_TEMPERATURE, &coreCount, &coreTemp, &info_count);
    return stats;
}