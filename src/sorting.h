#ifndef SORTING_H
#define SORTING_H

#include <vector>
#include <utility>
#include <string>
#include "structures.h"

// Сортировка по времени
bool compareByTime(const WarehouseData& a, const WarehouseData& b);
void sortByTime(std::vector<WarehouseData>& data);

// Сортировка балансов по убыванию
bool compareBalancesDesc(const std::pair<std::string, int>& a, const std::pair<std::string, int>& b);

#endif // SORTING_H
