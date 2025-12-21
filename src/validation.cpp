#include "validation.h"
#include <regex>
#include <algorithm>

bool exists(const std::vector<WarehouseData>& data, const std::string& sku) {
    for (const auto& item : data) {
        if (item.sku == sku) return true;
    }
    return false;
}

bool isValidISOTimestamp(const std::string& ts) {
    if (ts.length() < 19) return false;
    std::regex iso_pattern("\\d{4}-\\d{2}-\\d{2}T\\d{2}:\\d{2}:\\d{2}");
    return std::regex_match(ts, iso_pattern);
}

int currentBalance(const std::vector<WarehouseData>& data, const std::string& sku) {
    int balance = 0;
    for (const auto& item : data) {
        if (item.sku == sku) {
            if (item.movement == "in") balance += item.qty;
            else if (item.movement == "out") balance -= item.qty;
        }
    }
    return balance;
}

bool isValidData(const WarehouseData& item, const std::vector<WarehouseData>& existingData) {
    if (item.sku.empty()) return false;
    if (!isValidISOTimestamp(item.ts)) return false;
    if (item.movement != "in" && item.movement != "out") return false;
    if (item.qty <= 0) return false;

    if (item.movement == "out") {
        int current_balance = currentBalance(existingData, item.sku);
        if (item.qty > current_balance) return false;
    }

    return true;
}
