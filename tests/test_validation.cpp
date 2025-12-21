#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include "../src/warehouse_system.cpp"

// Вспомогательная функция для тестирования
bool testValidISOTimestamp() {
    std::cout << "  testValidISOTimestamp... ";
    
    // Тест 1: Корректные временные метки
    if (!isValidISOTimestamp("2024-01-01T10:30:45")) {
        std::cout << "✗ FAIL: Корректная метка отвергнута\n";
        return false;
    }
    
    // Тест 2: Еще одна корректная метка
    if (!isValidISOTimestamp("2024-12-31T23:59:59")) {
        std::cout << "✗ FAIL: Корректная метка отвергнута\n";
        return false;
    }
    
    // Тест 3: Неправильный формат
    if (isValidISOTimestamp("2024-01-01")) {
        std::cout << "✗ FAIL: Неправильный формат принят\n";
        return false;
    }
    
    // Тест 4: Пустая строка
    if (isValidISOTimestamp("")) {
        std::cout << "✗ FAIL: Пустая строка принята\n";
        return false;
    }
    
    // Тест 5: Некорректное время
    if (isValidISOTimestamp("2024-13-01T00:00:00")) {
        std::cout << "✗ FAIL: Некорректный месяц принят\n";
        return false;
    }
    
    std::cout << "✓ PASS\n";
    return true;
}

bool testIsValidData() {
    std::cout << "  testIsValidData... ";
    
    std::vector<WarehouseData> existingData;
    
    // Тест 1: Валидные данные
    WarehouseData validItem = {"SKU-001", "2024-01-01T10:00:00", "in", 100};
    if (!isValidData(validItem, existingData)) {
        std::cout << "✗ FAIL: Валидные данные отвергнуты\n";
        return false;
    }
    
    // Тест 2: Пустой SKU
    WarehouseData emptySku = {"", "2024-01-01T10:00:00", "in", 100};
    if (isValidData(emptySku, existingData)) {
        std::cout << "✗ FAIL: Пустой SKU принят\n";
        return false;
    }
    
    // Тест 3: Неправильное движение
    WarehouseData invalidMovement = {"SKU-001", "2024-01-01T10:00:00", "invalid", 100};
    if (isValidData(invalidMovement, existingData)) {
        std::cout << "✗ FAIL: Неправильное движение принято\n";
        return false;
    }
    
    // Тест 4: Отрицательное количество
    WarehouseData negativeQty = {"SKU-001", "2024-01-01T10:00:00", "in", -10};
    if (isValidData(negativeQty, existingData)) {
        std::cout << "✗ FAIL: Отрицательное количество принято\n";
        return false;
    }
    
    // Тест 5: Нулевое количество
    WarehouseData zeroQty = {"SKU-001", "2024-01-01T10:00:00", "in", 0};
    if (isValidData(zeroQty, existingData)) {
        std::cout << "✗ FAIL: Нулевое количество принято\n";
        return false;
    }
    
    std::cout << "✓ PASS\n";
    return true;
}

bool testCurrentBalance() {
    std::cout << "  testCurrentBalance... ";
    
    std::vector<WarehouseData> testData = {
        {"SKU-001", "2024-01-01T10:00:00", "in", 100},
        {"SKU-001", "2024-01-02T11:00:00", "out", 30},
        {"SKU-001", "2024-01-03T12:00:00", "in", 50},
        {"SKU-002", "2024-01-01T10:00:00", "in", 200}
    };
    
    // Тест 1: Баланс для существующего SKU
    if (currentBalance(testData, "SKU-001") != 120) {
        std::cout << "✗ FAIL: Неправильный расчет баланса\n";
        return false;
    }
    
    // Тест 2: Баланс для другого SKU
    if (currentBalance(testData, "SKU-002") != 200) {
        std::cout << "✗ FAIL: Неправильный расчет баланса SKU-002\n";
        return false;
    }
    
    // Тест 3: Баланс для несуществующего SKU
    if (currentBalance(testData, "SKU-999") != 0) {
        std::cout << "✗ FAIL: Баланс несуществующего SKU не 0\n";
        return false;
    }
    
    std::cout << "✓ PASS\n";
    return true;
}

bool testExists() {
    std::cout << "  testExists... ";
    
    std::vector<WarehouseData> testData = {
        {"SKU-001", "2024-01-01T10:00:00", "in", 100},
        {"SKU-002", "2024-01-02T11:00:00", "in", 200}
    };
    
    // Тест 1: Существующий SKU
    if (!exists(testData, "SKU-001")) {
        std::cout << "✗ FAIL: Существующий SKU не найден\n";
        return false;
    }
    
    // Тест 2: Другой существующий SKU
    if (!exists(testData, "SKU-002")) {
        std::cout << "✗ FAIL: Существующий SKU-002 не найден\n";
        return false;
    }
    
    // Тест 3: Несуществующий SKU
    if (exists(testData, "SKU-999")) {
        std::cout << "✗ FAIL: Несуществующий SKU найден\n";
        return false;
    }
    
    std::cout << "✓ PASS\n";
    return true;
}

int main() {
    std::cout << "[TEST] test_validation.cpp\n";
    std::cout << "===========================\n";
    
    int passed = 0;
    int total = 4;
    
    if (testValidISOTimestamp()) passed++;
    if (testIsValidData()) passed++;
    if (testCurrentBalance()) passed++;
    if (testExists()) passed++;
    
    std::cout << "\n=== РЕЗУЛЬТАТЫ ===\n";
    std::cout << "Пройдено тестов: " << passed << "/" << total << "\n";
    
    if (passed == total) {
        std::cout << "✓ ВСЕ ТЕСТЫ ПРОЙДЕНЫ\n";
        return 0;
    } else {
        std::cout << "✗ ТЕСТЫ ПРОВАЛЕНЫ\n";
        return 1;
    }
}
