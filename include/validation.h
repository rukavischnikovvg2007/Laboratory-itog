#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>
#include <vector>
#include "structures.h"

bool exists(const std::vector<WarehouseData>& data, const std::string& sku);
bool isValidISOTimestamp(const std::string& ts);
bool isValidData(const WarehouseData& item, const std::vector<WarehouseData>& existingData);
int currentBalance(const std::vector<WarehouseData>& data, const std::string& sku);

#endif // VALIDATION_H
