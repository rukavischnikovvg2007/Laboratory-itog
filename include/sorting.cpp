#include "sorting.h"
#include <algorithm>

bool compareByTime(const WarehouseData& a, const WarehouseData& b) {
    return a.ts < b.ts;
}

void sortByTime(std::vector<WarehouseData>& data) {
    std::sort(data.begin(), data.end(), compareByTime);
}

bool compareBalancesDesc(const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
    return a.second > b.second;
}
