#pragma once

#include <cstdint>
//sysctl vm.swapusage hw.memsize hw.memsize_usable hw.pagesize vm.swapusage kern.memorystatus_vm_pressure_level
//vm.swapusage: total = 0.00M  used = 0.00M  free = 0.00M  (encrypted)
//hw.memsize: 17179869184
//hw.memsize_usable: 16545660928
//hw.pagesize: 16384
//vm.swapusage: total = 0.00M  used = 0.00M  free = 0.00M  (encrypted)
//kern.memorystatus_vm_pressure_level: 1

struct RamInfo {
    uint64_t total{};
    uint64_t used{};
    uint64_t available{};
    uint64_t cache{};
    uint64_t free{};
    uint64_t swapTotal{};
    uint64_t swapUsed{};
    uint64_t swapFree{};
    int pressureLevel{};
};

RamInfo getRamInfo();
