#include "analysis.h"
#include "validation.h"
#include "sorting.h"
#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <set>

using namespace std;

// Функция для проверки отрицательных остатков
void checkNegativeBalances(const vector<WarehouseData>& data) {
    map<string, int> balances;
    bool has_negatives = false;

    for (const auto& item : data) {
        if (balances.find(item.sku) == balances.end()) {
            balances[item.sku] = 0;
        }

        if (item.movement == "in") {
            balances[item.sku] += item.qty;
        }
        else if (item.movement == "out") {
            balances[item.sku] -= item.qty;
        }
    }

    for (const auto& balance : balances) {
        if (balance.second < 0) {
            cout << "Внимание: Отрицательный остаток для SKU " << balance.first
                << ": " << balance.second << endl;
            has_negatives = true;
        }
    }

    if (!has_negatives) {
        cout << "Отрицательных остатков не обнаружено" << endl;
    }
    else {
        cout << "Обнаружены отрицательные остатки!" << endl;
    }
}

// Функция для получения топа остатков
void getTopBalances(const vector<WarehouseData>& data, int topSize) {
    map<string, int> balances;

    for (const auto& item : data) {
        if (balances.find(item.sku) == balances.end()) {
            balances[item.sku] = 0;
        }

        if (item.movement == "in") {
            balances[item.sku] += item.qty;
        }
        else if (item.movement == "out") {
            balances[item.sku] -= item.qty;
        }
    }

    vector<pair<string, int>> sortedBalances(balances.begin(), balances.end());
    sort(sortedBalances.begin(), sortedBalances.end(), compareBalancesDesc);

    if (sortedBalances.empty()) {
        cout << "Нет данных для формирования топа" << endl;
        return;
    }

    cout << "\nТоп-" << min(topSize, static_cast<int>(sortedBalances.size())) << " остатков:" << endl;
    cout << "------------------------" << endl;
    for (int i = 0; i < min(topSize, static_cast<int>(sortedBalances.size())); ++i) {
        cout << setw(2) << (i + 1) << ". " << setw(15) << left << sortedBalances[i].first 
             << " : " << setw(6) << right << sortedBalances[i].second << endl;
    }
}

// Функция для вывода полной сводки по складу
void showFullSummary(const vector<WarehouseData>& data) {
    if (data.empty()) {
        cout << "Нет данных для отображения сводки." << endl;
        return;
    }

    cout << "\n=== ПОЛНАЯ СВОДКА ПО СКЛАДУ ===" << endl;
    cout << "=================================" << endl;
    cout << "Всего записей в базе: " << data.size() << endl;

    if (data.size() < 5) {
        cout << "\nМало данных для полноценной статистики." << endl;
        cout << "Записи в базе:" << endl;
        cout << "----------------------------------------" << endl;

        vector<WarehouseData> sorted_data = data;
        sortByTime(sorted_data);

        for (size_t i = 0; i < sorted_data.size(); ++i) {
            cout << setw(3) << (i + 1) << ". " << sorted_data[i].ts << " - " 
                 << setw(10) << left << sorted_data[i].sku << " [" 
                 << (sorted_data[i].movement == "in" ? "+" : "-")
                 << setw(4) << right << sorted_data[i].qty << " ед.]" << endl;
        }

        checkNegativeBalances(data);
        return;
    }

    checkNegativeBalances(data);

    map<string, int> balances;
    map<string, int> transaction_counts;

    for (const auto& item : data) {
        if (balances.find(item.sku) == balances.end()) {
            balances[item.sku] = 0;
            transaction_counts[item.sku] = 0;
        }

        if (item.movement == "in") {
            balances[item.sku] += item.qty;
        }
        else if (item.movement == "out") {
            balances[item.sku] -= item.qty;
        }

        transaction_counts[item.sku]++;
    }

    cout << "\nОБЩАЯ СТАТИСТИКА:" << endl;
    cout << "Всего SKU: " << balances.size() << endl;

    int total_transactions = 0;
    for (const auto& tc : transaction_counts) {
        total_transactions += tc.second;
    }
    cout << "Всего транзакций: " << total_transactions << endl;

    if (!balances.empty()) {
        auto max_balance = max_element(balances.begin(), balances.end(),
            [](const pair<string, int>& a, const pair<string, int>& b) -> bool {
                return a.second < b.second;
            });
        auto min_balance = min_element(balances.begin(), balances.end(),
            [](const pair<string, int>& a, const pair<string, int>& b) -> bool {
                return a.second < b.second;
            });

        cout << "\nМаксимальный остаток:" << endl;
        cout << "  " << max_balance->first << " = " << max_balance->second << " ед." << endl;
        cout << "\nМинимальный остаток:" << endl;
        cout << "  " << min_balance->first << " = " << min_balance->second << " ед." << endl;
    }

    getTopBalances(data, min(10, static_cast<int>(balances.size())));
}

// Функция для измерения производительности
void benchmark(const vector<WarehouseData>& data) {
    if (data.empty()) {
        cout << "\nНет данных для тестирования производительности" << endl;
        return;
    }

    cout << "\n=== ТЕСТ ПРОИЗВОДИТЕЛЬНОСТИ ===" << endl;
    cout << "================================" << endl;
    cout << "Количество записей: " << data.size() << endl;

    vector<pair<string, chrono::microseconds>> timings;

    {
        cout << "\n1. Тест сортировки по времени..." << endl;
        vector<WarehouseData> test_data = data;
        auto start = chrono::high_resolution_clock::now();
        sortByTime(test_data);
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        timings.push_back({ "Сортировка по времени", duration });
        cout << "   Время: " << duration.count() << " мкс" << endl;
    }

    {
        cout << "2. Тест подсчета балансов..." << endl;
        auto start = chrono::high_resolution_clock::now();

        map<string, int> balances;
        for (const auto& item : data) {
            if (balances.find(item.sku) == balances.end()) {
                balances[item.sku] = 0;
            }
            if (item.movement == "in") {
                balances[item.sku] += item.qty;
            }
            else if (item.movement == "out") {
                balances[item.sku] -= item.qty;
            }
        }

        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        timings.push_back({ "Подсчет балансов", duration });
        cout << "   Время: " << duration.count() << " мкс" << endl;
        cout << "   Уникальных SKU: " << balances.size() << endl;
    }

    {
        cout << "3. Тест проверки отрицательных остатков..." << endl;
        auto start = chrono::high_resolution_clock::now();

        map<string, int> balances;
        for (const auto& item : data) {
            if (balances.find(item.sku) == balances.end()) {
                balances[item.sku] = 0;
            }
            if (item.movement == "in") {
                balances[item.sku] += item.qty;
            }
            else if (item.movement == "out") {
                balances[item.sku] -= item.qty;
            }
        }

        int negative_count = 0;
        for (const auto& balance : balances) {
            if (balance.second < 0) {
                negative_count++;
            }
        }

        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        timings.push_back({ "Проверка отрицательных остатков", duration });
        cout << "   Время: " << duration.count() << " мкс" << endl;
        cout << "   Отрицательных остатков: " << negative_count << endl;
    }

    {
        cout << "4. Тест создания топа остатков..." << endl;
        auto start = chrono::high_resolution_clock::now();

        map<string, int> balances;
        for (const auto& item : data) {
            if (balances.find(item.sku) == balances.end()) {
                balances[item.sku] = 0;
            }
            if (item.movement == "in") {
                balances[item.sku] += item.qty;
            }
            else if (item.movement == "out") {
                balances[item.sku] -= item.qty;
            }
        }

        vector<pair<string, int>> sortedBalances(balances.begin(), balances.end());
        sort(sortedBalances.begin(), sortedBalances.end(), compareBalancesDesc);

        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        timings.push_back({ "Создание топа остатков", duration });
        cout << "   Время: " << duration.count() << " мкс" << endl;
    }

    {
        cout << "5. Тест поиска по SKU..." << endl;

        set<string> unique_skus;
        for (const auto& item : data) {
            unique_skus.insert(item.sku);
        }

        vector<string> test_skus;
        if (!unique_skus.empty()) {
            vector<string> sku_vector(unique_skus.begin(), unique_skus.end());
            int test_count = min(10, static_cast<int>(sku_vector.size()));

            for (int i = 0; i < test_count; i++) {
                test_skus.push_back(sku_vector[i % sku_vector.size()]);
            }
        }

        auto start = chrono::high_resolution_clock::now();

        for (const auto& sku : test_skus) {
            int balance = 0;
            for (const auto& item : data) {
                if (item.sku == sku) {
                    if (item.movement == "in") balance += item.qty;
                    else if (item.movement == "out") balance -= item.qty;
                }
            }
        }

        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        timings.push_back({ "Поиск по SKU (" + to_string(test_skus.size()) + " SKU)", duration });
        cout << "   Время: " << duration.count() << " мкс" << endl;
        cout << "   Протестировано SKU: " << test_skus.size() << endl;
    }

    {
        cout << "6. Тест подсчета статистики транзакций..." << endl;
        auto start = chrono::high_resolution_clock::now();

        map<string, int> transaction_counts;
        int total_in = 0, total_out = 0;
        int total_qty_in = 0, total_qty_out = 0;

        for (const auto& item : data) {
            if (transaction_counts.find(item.sku) == transaction_counts.end()) {
                transaction_counts[item.sku] = 0;
            }
            transaction_counts[item.sku]++;

            if (item.movement == "in") {
                total_in++;
                total_qty_in += item.qty;
            }
            else {
                total_out++;
                total_qty_out += item.qty;
            }
        }

        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        timings.push_back({ "Статистика транзакций", duration });
        cout << "   Время: " << duration.count() << " мкс" << endl;
        cout << "   Всего транзакций: " << (total_in + total_out) << endl;
    }

    cout << "\n=== СВОДКА ПРОИЗВОДИТЕЛЬНОСТИ ===" << endl;
    cout << "=================================" << endl;

    chrono::microseconds total_time(0);
    string fastest_op = "";
    string slowest_op = "";
    chrono::microseconds fastest_time = chrono::microseconds::max();
    chrono::microseconds slowest_time = chrono::microseconds::min();

    for (const auto& timing : timings) {
        total_time += timing.second;
        if (timing.second < fastest_time) {
            fastest_time = timing.second;
            fastest_op = timing.first;
        }
        if (timing.second > slowest_time) {
            slowest_time = timing.second;
            slowest_op = timing.first;
        }
    }

    cout << "Всего записей: " << data.size() << endl;
    cout << "Общее время тестирования: " << total_time.count() << " мкс" << endl;
    cout << "Среднее время на запись: "
        << fixed << setprecision(2)
        << (data.size() > 0 ? static_cast<double>(total_time.count()) / data.size() : 0)
        << " мкс/запись" << endl;

    cout << "\nСамая быстрая операция: " << fastest_op
        << " (" << fastest_time.count() << " мкс)" << endl;
    cout << "Самая медленная операция: " << slowest_op
        << " (" << slowest_time.count() << " мкс)" << endl;

    cout << "\nДетализация по операциям:" << endl;
    cout << "-------------------------" << endl;
    for (const auto& timing : timings) {
        double percentage = (total_time.count() > 0) ?
            (timing.second.count() * 100.0 / total_time.count()) : 0;
        cout << setw(35) << left << timing.first << ": "
            << setw(8) << right << timing.second.count() << " мкс"
            << " (" << fixed << setprecision(1) << percentage << "%)" << endl;
    }

    cout << "\n=== ОЦЕНКА ПРОИЗВОДИТЕЛЬНОСТИ ===" << endl;
    cout << "=================================" << endl;
    if (total_time.count() < 1000000) {
        cout << "Отличная производительность" << endl;
    }
    else if (total_time.count() < 5000000) {
        cout << "Хорошая производительность" << endl;
    }
    else if (total_time.count() < 10000000) {
        cout << "Удовлетворительная производительность" << endl;
    }
    else {
        cout << "Требуется оптимизация" << endl;
    }
}

// Функция для показа информации по SKU
void showSKUInfo(const vector<WarehouseData>& data, const string& sku) {
    cout << "\n=== ИНФОРМАЦИЯ ПО SKU: " << sku << " ===" << endl;
    cout << "==================================" << endl;

    if (!exists(data, sku)) {
        cout << "SKU " << sku << " не найден в базе данных" << endl;
        return;
    }

    int balance = currentBalance(data, sku);
    cout << "Текущий остаток: " << balance << " ед." << endl;

    int in_count = 0, out_count = 0;
    int in_qty = 0, out_qty = 0;
    vector<WarehouseData> sku_transactions;

    for (const auto& item : data) {
        if (item.sku == sku) {
            sku_transactions.push_back(item);
            if (item.movement == "in") {
                in_count++;
                in_qty += item.qty;
            }
            else if (item.movement == "out") {
                out_count++;
                out_qty += item.qty;
            }
        }
    }

    cout << "\nСТАТИСТИКА:" << endl;
    cout << "  Приходов: " << in_count << " на " << in_qty << " ед." << endl;
    cout << "  Расходов: " << out_count << " на " << out_qty << " ед." << endl;
    cout << "  Всего операций: " << (in_count + out_count) << endl;

    if (!sku_transactions.empty()) {
        cout << "\nВСЕ ОПЕРАЦИИ:" << endl;
        sort(sku_transactions.begin(), sku_transactions.end(), compareByTime);
        for (const auto& trans : sku_transactions) {
            cout << "  " << trans.ts << " - "
                << (trans.movement == "in" ? "ПРИХОД" : "РАСХОД")
                << " " << trans.qty << " ед." << endl;
        }
    }
}
