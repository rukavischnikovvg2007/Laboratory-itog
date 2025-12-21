#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <sstream>
#include "../src/warehouse_system.cpp"

bool testParseSimpleJSON() {
    std::cout << "  testParseSimpleJSON... ";
    
    std::vector<WarehouseData> data;
    
    // Создаем тестовый JSON
    std::string json = R"([
    {
        "sku": "TEST-001",
        "ts": "2024-01-01T10:00:00",
        "movement": "in",
        "qty": 100
    },
    {
        "sku": "TEST-002",
        "ts": "2024-01-02T11:00:00",
        "movement": "out",
        "qty": 50
    }
])";
    
    // Сохраняем во временный файл
    std::ofstream file("test_temp.json");
    file << json;
    file.close();
    
    // Парсим файл
    bool result = readSingleJSONFile("test_temp.json", data);
    
    // Удаляем временный файл
    std::remove("test_temp.json");
    
    if (!result || data.size() != 2) {
        std::cout << "✗ FAIL: Неправильное количество записей: " << data.size() << "\n";
        return false;
    }
    
    // Проверяем первую запись
    if (data[0].sku != "TEST-001" || data[0].ts != "2024-01-01T10:00:00" || 
        data[0].movement != "in" || data[0].qty != 100) {
        std::cout << "✗ FAIL: Первая запись парсится неправильно\n";
        return false;
    }
    
    // Проверяем вторую запись
    if (data[1].sku != "TEST-002" || data[1].ts != "2024-01-02T11:00:00" || 
        data[1].movement != "out" || data[1].qty != 50) {
        std::cout << "✗ FAIL: Вторая запись парсится неправильно\n";
        return false;
    }
    
    std::cout << "✓ PASS\n";
    return true;
}

bool testParseEmptyJSON() {
    std::cout << "  testParseEmptyJSON... ";
    
    std::vector<WarehouseData> data;
    
    // Создаем пустой JSON массив
    std::string json = "[]";
    
    std::ofstream file("test_temp_empty.json");
    file << json;
    file.close();
    
    bool result = readSingleJSONFile("test_temp_empty.json", data);
    
    std::remove("test_temp_empty.json");
    
    if (!result || !data.empty()) {
        std::cout << "✗ FAIL: Пустой JSON обработан неправильно\n";
        return false;
    }
    
    std::cout << "✓ PASS\n";
    return true;
}

bool testParseInvalidJSON() {
    std::cout << "  testParseInvalidJSON... ";
    
    std::vector<WarehouseData> data;
    
    // Создаем невалидный JSON (без скобок)
    std::string json = R"(
        "sku": "TEST-001",
        "ts": "2024-01-01T10:00:00",
        "movement": "in",
        "qty": 100
    )";
    
    std::ofstream file("test_temp_invalid.json");
    file << json;
    file.close();
    
    bool result = readSingleJSONFile("test_temp_invalid.json", data);
    
    std::remove("test_temp_invalid.json");
    
    // Невалидный JSON должен вернуть false
    if (result) {
        std::cout << "✗ FAIL: Невалидный JSON принят\n";
        return false;
    }
    
    std::cout << "✓ PASS\n";
    return true;
}

int main() {
    std::cout << "[TEST] test_json_parsing.cpp\n";
    std::cout << "============================\n";
    
    int passed = 0;
    int total = 3;
    
    if (testParseSimpleJSON()) passed++;
    if (testParseEmptyJSON()) passed++;
    if (testParseInvalidJSON()) passed++;
    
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
