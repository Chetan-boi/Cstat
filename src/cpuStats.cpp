#include "cpuStats.hpp"
#include "utils.hpp"

#include <iostream>
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/hidsystem/IOHIDEventSystemClient.h>
#include <string>
#include <mach/mach.h>
#include <sys/sysctl.h>
#include <stdlib.h>
#include <chrono>
#include <thread>

extern "C" {
typedef double IOHIDFloat;
typedef struct __IOHIDEvent *IOHIDEventRef;
typedef struct __IOHIDServiceClient *IOHIDServiceClientRef;

#define IOHIDEventFieldBase(type) (type << 16)
#define kIOHIDEventTypeTemperature 15

IOHIDEventRef IOHIDServiceClientCopyEvent(IOHIDServiceClientRef, int64_t, int32_t, int64_t);
IOHIDFloat IOHIDEventGetFloatValue(IOHIDEventRef event, int32_t field);
IOHIDEventSystemClientRef IOHIDEventSystemClientCreate(CFAllocatorRef allocator);
CFStringRef IOHIDServiceClientCopyProperty(IOHIDServiceClientRef service, CFStringRef property);
int IOHIDEventSystemClientSetMatching(IOHIDEventSystemClientRef client, CFDictionaryRef match);
} // extern "C"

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

// Cores stuff
    // get Core count
    size = sizeof(stats.core_count);
    if (sysctlbyname("machdep.cpu.core_count",&stats.core_count,&size,nullptr,0)) {
        std::cerr << "Invalid Key : machdep.cpu.core_count";
        exit(1);
    }

    processor_info_array_t core_info;
    mach_msg_type_number_t info_count;

//  ------------------- ---This mac----         -------#define int----                     --------------  --uint--
    host_processor_info(mach_host_self(), PROCESSOR_CPU_LOAD_INFO, reinterpret_cast<natural_t *>(&stats.core_count),
    &core_info, &info_count);

    const auto* info = reinterpret_cast<processor_cpu_load_info_t>(core_info);

    // second reading, 500 ms later
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    processor_info_array_t core_info2;
    host_processor_info(mach_host_self(), PROCESSOR_CPU_LOAD_INFO, reinterpret_cast<natural_t *>(&stats.core_count),
    &core_info2, &info_count);
    auto* info2 = reinterpret_cast<processor_cpu_load_info_t>(core_info2);

    size_t e_core_count = 0;
    size = sizeof(e_core_count);
    if (sysctlbyname("hw.perflevel1.logicalcpu", &e_core_count, &size, nullptr, 0)) {
        std::cerr << "Invalid Key : hw.perflevel1.logicalcpu";
        e_core_count = 0;
    }

    double used{};
    double total{};
    for (size_t i = 0; i < stats.core_count; ++i) {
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
        used += core_new_used - core_prev_used;
        total += core_new_complete - core_prev_complete;
    }
    // calc cpu usage
    stats.usage = used / total * 100;

    vm_deallocate(mach_task_self(), reinterpret_cast<vm_address_t>(core_info), info_count * sizeof(integer_t));
    vm_deallocate(mach_task_self(), reinterpret_cast<vm_address_t>(core_info2), info_count * sizeof(integer_t));

    // Get temperature, IDK wtf is going on here
	IOHIDEventSystemClientRef system = IOHIDEventSystemClientCreate(kCFAllocatorDefault);
	CFArrayRef matchingsrvs = IOHIDEventSystemClientCopyServices(system);
    CFIndex count =  CFArrayGetCount(matchingsrvs);
    double temp_sum = 0;
    int temp_count = 0;
    for (int i = 0; i < count; ++i) {
        const auto sc = (IOHIDServiceClientRef)CFArrayGetValueAtIndex(matchingsrvs, i);
        const auto name = IOHIDServiceClientCopyProperty(sc, CFSTR("Product"));
        if (!name)
            continue;
        char str[1024];
        CFStringGetCString(name, str, 1024, kCFStringEncodingUTF8);
        CFRelease(name);
        if (std::string(str).find("tdie") == std::string::npos)
            continue;
        IOHIDEventRef event = IOHIDServiceClientCopyEvent(sc, kIOHIDEventTypeTemperature, 0, 0);
        temp_sum += IOHIDEventGetFloatValue(event, IOHIDEventFieldBase(kIOHIDEventTypeTemperature));
        temp_count++;
        CFRelease(event);
    }
    CFRelease(matchingsrvs);
    CFRelease(system);
    if (temp_count > 0)
        stats.temp = temp_sum / temp_count;

    return stats;
}