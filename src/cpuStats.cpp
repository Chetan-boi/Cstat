#include "cpuStats.hpp"

#include <iostream>
#include <format>
#include <mach/mach.h>
#include <sys/sysctl.h>
#include <stdlib.h>
#include <chrono>
#include <format>
#include <thread>

static std::ostream& operator<<(std::ostream& os, const CoreType type) {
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
              << std::format("{:.0f}", core.usage) << "%";
}

std::ostream& operator<<(std::ostream& os, const CpuStats& stats) {
    os << "Cpu STATS\n\n";
    os << "CPU: " << stats.name << '\n'
       << "Usage: " << std::format("{:.2f}",stats.usage) << "% | Temp: " << stats.temp_c << "°C\n"
       << "Load Avg: " << stats.load_average[0] << ", "
       << stats.load_average[1] << ", "
       << stats.load_average[2] << '\n'
       << "Cores (" << stats.core_count << "):\n";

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

    getloadavg(stats.load_average.data(), 3);

    // get CPU usage %
    host_cpu_load_info_data_t load_info; // Struct with int array 4 elements
//  -----unsigned int----- ---------------- = ------------4-----------
    mach_msg_type_number_t host_info_outCnt = HOST_CPU_LOAD_INFO_COUNT;

//  ------------------------   --This mac---        ---------3----------  ---------------  --*int---   -int array-   -----count-----
    host_statistics( mach_host_self(), HOST_CPU_LOAD_INFO, reinterpret_cast<host_info_t>(&load_info), &host_info_outCnt);
    double prev_complete = load_info.cpu_ticks[CPU_STATE_IDLE] + load_info.cpu_ticks[CPU_STATE_USER] + load_info.cpu_ticks[CPU_STATE_SYSTEM] + load_info.cpu_ticks[CPU_STATE_NICE];
    double prev_used     = prev_complete - load_info.cpu_ticks[CPU_STATE_IDLE];

    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    host_statistics( mach_host_self(), HOST_CPU_LOAD_INFO, reinterpret_cast<host_info_t>(&load_info), &host_info_outCnt);
    double new_complete = load_info.cpu_ticks[CPU_STATE_IDLE] + load_info.cpu_ticks[CPU_STATE_USER] + load_info.cpu_ticks[CPU_STATE_SYSTEM] + load_info.cpu_ticks[CPU_STATE_NICE];
    double new_used     = new_complete - load_info.cpu_ticks[CPU_STATE_IDLE];

    stats.usage = (new_used - prev_used) * 100 / (new_complete - prev_complete);

// Cores stuff

    // get Core count
    size = sizeof(stats.core_count);
    if (sysctlbyname("machdep.cpu.core_count",&stats.core_count,&size,nullptr,0)) {
        std::cerr << "Invalid Key : machdep.cpu.core_count";
        exit(1);
    }

    processor_info_array_t core_info;
    mach_msg_type_number_t info_count;

    host_processor_info(mach_host_self(), PROCESSOR_CPU_LOAD_INFO, reinterpret_cast<natural_t *>(&stats.core_count),
    &core_info, &info_count);

    const auto* info = reinterpret_cast<processor_cpu_load_info_t>(core_info);

    // second reading, 500 ms later
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    processor_info_array_t core_info2;
    host_processor_info(mach_host_self(), PROCESSOR_CPU_LOAD_INFO, reinterpret_cast<natural_t *>(&stats.core_count),
    &core_info2, &info_count);
    auto* info2 = reinterpret_cast<processor_cpu_load_info_t>(core_info2);

    int e_core_count = 0;
    size = sizeof(e_core_count);
    if (sysctlbyname("hw.perflevel1.logicalcpu", &e_core_count, &size, nullptr, 0)) {
        std::cerr << "Invalid Key : hw.perflevel1.logicalcpu";
        e_core_count = 0;
    }

    for (int i = 0; i < stats.core_count; ++i) {
        double core_prev_complete = info[i].cpu_ticks[CPU_STATE_IDLE] + info[i].cpu_ticks[CPU_STATE_USER] + info[i].cpu_ticks[CPU_STATE_SYSTEM] + info[i].cpu_ticks[CPU_STATE_NICE];
        double core_prev_used     = core_prev_complete - info[i].cpu_ticks[CPU_STATE_IDLE];

        double core_new_complete = info2[i].cpu_ticks[CPU_STATE_IDLE] + info2[i].cpu_ticks[CPU_STATE_USER] + info2[i].cpu_ticks[CPU_STATE_SYSTEM] + info2[i].cpu_ticks[CPU_STATE_NICE];
        double core_new_used     = core_new_complete - info2[i].cpu_ticks[CPU_STATE_IDLE];

        CpuCoreStats core{};
        core.core_index = i;
        if (i < e_core_count) core.type = CoreType::Efficiency;
        else core.type = CoreType::Performance;
        core.usage = (core_new_used - core_prev_used) * 100 / (core_new_complete - core_prev_complete);
        stats.cores.push_back(core);
    }

    return stats;
}