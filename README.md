# Cstat
Cstat is a resource monitor for macOS written in C++. 

It pulls battery, CPU, and RAM stats straight from IOKit, CoreFoundation, Mach, and sysctl and redraws them in the terminal.

## Screenshots

Next to btop
![Cstat Demo](assets/Next_to_BTOP.png)

Under load:
![Cstat under load](assets/Under_load.png)

## What is shows

- Battery percentage, charging state, low power mode, and time left until empty or full
- CPU brand, load average, overall usage, and per-core usage
- Die temperature from `IOHIDEventSystemClient` sensors with `tdie` in the name
- Total, free, cached, available, and used RAM along with swap usage and VM pressure level

It redraws in place with ANSI escape codes and colors the bars from green to yellow to red depending on usage

## Why I made it
I always wanted to make something like this since i got a new macbook, I missed the window's task manager and the ones available were SLOP..

## How it works

| Module | What it queries |
| --- | --- |
| `batteryStatus.cpp` | `IOPSCopyPowerSourcesInfo` and `IOPSGetPowerSourceDescription` from `IOKit/ps` |
| `cpuStats.cpp` | `sysctlbyname` for CPU info and core count, `host_processor_info` twice to calculate usage, `IOHIDEventSystemClient` for `tdie` thermal sensors |
| `ramInfo.cpp` | `hw.memsize`, `host_statistics64` (`HOST_VM_INFO64`), `vm.swapusage`, and `kern.memorystatus_vm_pressure_level` |


## Build
```bash
git clone https://github.com/Chetan-boi/Cstat
cd Cstat
cmake -B Build
cmake --build Build
./Build/Cstat
```
