#!/bin/bash

echo "==========================================="
echo "    САМОТЕСТЫ СИСТЕМЫ УЧЕТА СКЛАДА"
echo "==========================================="
echo "Дата: $(date)"
echo

# Создаем папку для логов если её нет
mkdir -p ../docs

# Логируем запуск
echo "=== ЛОГ ТЕСТИРОВАНИЯ ===" > ../docs/test_log.txt
echo "Дата: $(date)" >> ../docs/test_log.txt
echo >> ../docs/test_log.txt

echo "[1] Компиляция тестов..."
echo "[$(date +%H:%M:%S)] Компиляция тестов..." >> ../docs/test_log.txt

# Компилируем тесты
g++ -std=c++17 ../tests/test_validation.cpp -o test_validation
if [ $? -ne 0 ]; then
    echo "Ошибка компиляции test_validation.cpp"
    echo "[$(date +%H:%M:%S)] ОШИБКА компиляции test_validation.cpp" >> ../docs/test_log.txt
    exit 1
fi

g++ -std=c++17 ../tests/test_json_parsing.cpp -o test_json_parsing
if [ $? -ne 0 ]; then
    echo "Ошибка компиляции test_json_parsing.cpp"
    echo "[$(date +%H:%M:%S)] ОШИБКА компиляции test_json_parsing.cpp" >> ../docs/test_log.txt
    exit 1
fi

g++ -std=c++17 ../tests/test_balance.cpp -o test_balance
if [ $? -ne 0 ]; then
    echo "Ошибка компиляции test_balance.cpp"
    echo "[$(date +%H:%M:%S)] ОШИБКА компиляции test_balance.cpp" >> ../docs/test_log.txt
    exit 1
fi

echo
echo "[2] Запуск тестов..."
echo >> ../docs/test_log.txt
echo "=== РЕЗУЛЬТАТЫ ТЕСТОВ ===" >> ../docs/test_log.txt
echo >> ../docs/test_log.txt

validation_passed=0
json_passed=0
balance_passed=0

echo
echo "--- Тесты валидации ---"
echo "[$(date +%H:%M:%S)] Тесты валидации" >> ../docs/test_log.txt
./test_validation
if [ $? -eq 0 ]; then
    echo "✓ Тесты валидации пройдены"
    echo "✓ PASS: test_validation" >> ../docs/test_log.txt
    validation_passed=1
else
    echo "✗ Тесты валидации провалены"
    echo "✗ FAIL: test_validation" >> ../docs/test_log.txt
fi

echo
echo "--- Тесты парсинга JSON ---"
echo "[$(date +%H:%M:%S)] Тесты парсинга JSON" >> ../docs/test_log.txt
./test_json_parsing
if [ $? -eq 0 ]; then
    echo "✓ Тесты парсинга JSON пройдены"
    echo "✓ PASS: test_json_parsing" >> ../docs/test_log.txt
    json_passed=1
else
    echo "✗ Тесты парсинга JSON провалены"
    echo "✗ FAIL: test_json_parsing" >> ../docs/test_log.txt
fi

echo
echo "--- Тесты расчета балансов ---"
echo "[$(date +%H:%M:%S)] Тесты расчета балансов" >> ../docs/test_log.txt
./test_balance
if [ $? -eq 0 ]; then
    echo "✓ Тесты расчета балансов пройдены"
    echo "✓ PASS: test_balance" >> ../docs/test_log.txt
    balance_passed=1
else
    echo "✗ Тесты расчета балансов провалены"
    echo "✗ FAIL: test_balance" >> ../docs/test_log.txt
fi

total_passed=$((validation_passed + json_passed + balance_passed))

echo
echo "==========================================="
echo "          ИТОГИ ТЕСТИРОВАНИЯ"
echo "==========================================="

echo >> ../docs/test_log.txt
echo "=== СВОДНАЯ СТАТИСТИКА ===" >> ../docs/test_log.txt
echo >> ../docs/test_log.txt

echo "Тесты валидации: $validation_passed/1"
echo "Тесты парсинга JSON: $json_passed/1"
echo "Тесты расчета балансов: $balance_passed/1"
echo "Всего пройдено: $total_passed/3"

echo "Тесты валидации: $validation_passed/1" >> ../docs/test_log.txt
echo "Тесты парсинга JSON: $json_passed/1" >> ../docs/test_log.txt
echo "Тесты расчета балансов: $balance_passed/1" >> ../docs/test_log.txt
echo "Всего пройдено: $total_passed/3" >> ../docs/test_log.txt

if [ $total_passed -eq 3 ]; then
    echo
    echo "✓ ВСЕ ТЕСТЫ УСПЕШНО ПРОЙДЕНЫ!"
    echo "✓ ВСЕ ТЕСТЫ УСПЕШНО ПРОЙДЕНЫ!" >> ../docs/test_log.txt
else
    echo
    echo "✗ НЕКОТОРЫЕ ТЕСТЫ ПРОВАЛЕНЫ"
    echo "✗ НЕКОТОРЫЕ ТЕСТЫ ПРОВАЛЕНЫ" >> ../docs/test_log.txt
fi

echo >> ../docs/test_log.txt
echo "Время окончания: $(date +%H:%M:%S)" >> ../docs/test_log.txt
echo "===========================================" >> ../docs/test_log.txt

# Очистка
rm -f test_validation test_json_parsing test_balance

echo
echo "Результаты сохранены в docs/test_log.txt"
