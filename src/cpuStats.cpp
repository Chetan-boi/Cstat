#include "cpuStats.hpp"

#include <mach/mach.h>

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

CpuStats getCpuStats() {

}
