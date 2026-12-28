#include "ramInfo.hpp"

#include "utils.hpp"
#include <sys/sysctl.h>

RamInfo getRamInfo() {
    RamInfo ramInfo;
    size_t size = sizeof(ramInfo.total);
    // get total ram
    sysctlbyname("hw.memsize",&ramInfo.total, &size, nullptr, 0);

    // get used ram

    // set available
    ramInfo.available = ramInfo.total - ramInfo.used;

    // get swap usage

    // get pressure level
    size = sizeof(ramInfo.pressureLevel);
    sysctlbyname("kern.memorystatus_vm_pressure_level",&ramInfo.pressureLevel, &size, nullptr, 0);

    return ramInfo;
}