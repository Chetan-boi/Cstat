#include "ramInfo.hpp"

#include <mach/mach_host.h>

#include "utils.hpp"
#include <sys/sysctl.h>

RamInfo getRamInfo() {
    RamInfo ramInfo;
    size_t size = sizeof(ramInfo.total);
    // get total ram
    sysctlbyname("hw.memsize",&ramInfo.total, &size, nullptr, 0);

    // get used ram
    vm_statistics64 info{};
    mach_msg_type_number_t s = HOST_VM_INFO64_COUNT;
    if (host_statistics64(mach_host_self(), HOST_VM_INFO64, reinterpret_cast<host_info64_t>(&info), &s)) {
        std::cerr << "Invalid Key : HOST_VM_INFO64";
        exit(1);
    }
    ramInfo.free = info.free_count * 16384ULL; // page size * 16kib
    ramInfo.cache = (info.inactive_count + info.purgeable_count) * 16384ULL;
    ramInfo.available      = ramInfo.cache + ramInfo.free;

    // set available and free
    ramInfo.used = ramInfo.total - ramInfo.available;

    // get swap usage
    struct xsw_usage swap{};
    size = sizeof(swap);
    sysctlbyname("vm.swapusage",&swap, &size, nullptr, 0);
    ramInfo.swapTotal = swap.xsu_total;
    ramInfo.swapUsed = swap.xsu_used;
    ramInfo.swapFree = swap.xsu_avail;

    // get pressure level
    size = sizeof(ramInfo.pressureLevel);
    sysctlbyname("kern.memorystatus_vm_pressure_level",&ramInfo.pressureLevel, &size, nullptr, 0);

    return ramInfo;
}