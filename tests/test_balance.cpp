#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <algorithm>
#include "../src/warehouse_system.cpp"

bool testNegativeBalanceCheck() {
    std::cout << "  testNegativeBalanceCheck... ";
    
    // Создаем тестовые данные с отрицательным балансом
    std::vector<WarehouseData> testData = {
        {"SKU-001", "2024-01-01T10:00:00", "in", 100},
        {"SKU-001", "2024-01-02T11:00:00", "out", 150}, // Создает отрицательный баланс
        {"SKU-002", "2024-01-03T12:00:00", "in", 200}
    };
    
    // Для этого теста нам нужен специальный вывод
    // Мы перенаправим вывод в строку
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    checkNegativeBalances(testData);
    
    std::cout.rdbuf(old);
    std::string output = buffer.str();
    
    // Проверяем, что функция нашла отрицательный баланс
    if (output.find("Отрицательный остаток") == std::string::npos) {
        std::cout << "✗ FAIL: Отрицательный баланс не обнаружен\n";
        return false;
    }
    
    std::cout << "✓ PASS\n";
    return true;
}

bool testTopBalances() {
    std::cout << "  testTopBalances... ";
    
    std::vector<WarehouseData> testData = {
        {"SKU-A", "2024-01-01T10:00:00", "in", 1000},
        {"SKU-B", "2024-01-02T11:00:00", "in", 500},
        {"SKU-A", "2024-01-03T12:00:00", "out", 200},
        {"SKU-C", "2024-01-04T13:00:00", "in", 700},
        {"SKU-B", "2024-01-05T14:00:00", "in", 300}
    };
    
    // Перенаправляем вывод
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    getTopBalances(testData, 3);
    
    std::cout.rdbuf(old);
    std::string output = buffer.str();
    
    // Проверяем, что в выводе есть ожидаемые SKU
    if (output.find("SKU-A") == std::string::npos || 
        output.find("SKU-C") == std::string::npos ||
        output.find("SKU-B") == std::string::npos) {
        std::cout << "✗ FAIL: Топ балансов неверный\n";
        return false;
    }
    
    std::cout << "✓ PASS\n";
    return true;
}

bool testSortByTime() {
    std::cout << "  testSortByTime... ";
    
    std::vector<WarehouseData> testData = {
        {"SKU-001", "2024-01-03T12:00:00", "in", 100},
        {"SKU-002", "2024-01-01T10:00:00", "in", 200},
        {"SKU-003", "2024-01-02T11:00:00", "in", 300}
    };
    
    sortByTime(testData);
    
    // Проверяем сортировку
    if (testData[0].ts != "2024-01-01T10:00:00" ||
        testData[1].ts != "2024-01-02T11:00:00" ||
        testData[2].ts != "2024-01-03T12:00:00") {
        std::cout << "✗ FAIL: Неправильная сортировка по времени\n";
        return false;
    }
    
    std::cout << "✓ PASS\n";
    return true;
}

bool testCompareBalancesDesc() {
    std::cout << "  testCompareBalancesDesc... ";
    
    std::pair<std::string, int> a = {"SKU-A", 100};
    std::pair<std::string, int> b = {"SKU-B", 50};
    std::pair<std::string, int> c = {"SKU-C", 150};
    
    // a > b должно возвращать true (100 > 50)
    if (!compareBalancesDesc(a, b)) {
        std::cout << "✗ FAIL: Сравнение a > b неверное\n";
        return false;
    }
    
    // c > a должно возвращать true (150 > 100)
    if (!compareBalancesDesc(c, a)) {
        std::cout << "✗ FAIL: Сравнение c > a неверное\n";
        return false;
    }
    
    // b > c должно возвращать false (50 > 150)
    if (compareBalancesDesc(b, c)) {
        std::cout << "✗ FAIL: Сравнение b > c неверное\n";
        return false;
    }
    
    std::cout << "✓ PASS\n";
    return true;
}

int main() {
    std::cout << "[TEST] test_balance.cpp\n";
    std::cout << "=======================\n";
    
    int passed = 0;
    int total = 4;
    
    if (testNegativeBalanceCheck()) passed++;
    if (testTopBalances()) passed++;
    if (testSortByTime()) passed++;
    if (testCompareBalancesDesc()) passed++;
    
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
