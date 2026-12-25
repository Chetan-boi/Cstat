#pragma once

#include <string>
#include <vector>
#include <array>

enum class CoreType {
    Efficiency,
    Performance
};

struct CpuCoreStats {
    size_t core_index;
    CoreType type;
    double usage{}; // in %
    //double temp_c{};
};

struct CpuStats {
    std::string name = std::string(1024, '\0');
    double usage{}; // in %
    double temp_c{};
    int core_count = 0;
    std::array<double, 3> load_average{};
    std::vector<CpuCoreStats> cores;
};

CpuStats getCpuStats();
std::ostream& operator<<(std::ostream&, const CpuStats&);
