#ifndef SORTING_H
#define SORTING_H

#include <vector>
#include <utility>
#include <string>
#include "structures.h"

bool compareByTime(const WarehouseData& a, const WarehouseData& b);
void sortByTime(std::vector<WarehouseData>& data);
bool compareBalancesDesc(const std::pair<std::string, int>& a, const std::pair<std::string, int>& b);

#endif
