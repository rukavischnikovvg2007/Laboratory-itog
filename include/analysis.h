#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <vector>
#include <string>
#include "structures.h"

// Проверка данных
void checkNegativeBalances(const std::vector<WarehouseData>& data);

// Аналитика
void getTopBalances(const std::vector<WarehouseData>& data, int topSize = 5);
void showFullSummary(const std::vector<WarehouseData>& data);
void showSKUInfo(const std::vector<WarehouseData>& data, const std::string& sku);

// Тестирование производительности
void benchmark(const std::vector<WarehouseData>& data);

#endif // ANALYSIS_H
