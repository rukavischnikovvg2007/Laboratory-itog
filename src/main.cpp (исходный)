#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <chrono>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <regex>
#include <utility>
#include <cstdlib>
#include <ctime>
#include <random>
#include <clocale>      
#include <climits>      
#include <set>          

using namespace std;

// Структура для хранения данных о складе
struct WarehouseData {
    string sku;
    string ts;
    string movement;
    int qty = 0;
};

// Функция для проверки существования SKU
bool exists(const vector<WarehouseData>& data, const string& sku) {
    for (const auto& item : data) {
        if (item.sku == sku) return true;
    }
    return false;
}

// Функция для проверки формата времени ISO 8601
bool isValidISOTimestamp(const string& ts) {
    if (ts.length() < 19) return false;
    regex iso_pattern("\\d{4}-\\d{2}-\\d{2}T\\d{2}:\\d{2}:\\d{2}");
    return regex_match(ts, iso_pattern);
}

// Функция для сортировки по времени
bool compareByTime(const WarehouseData& a, const WarehouseData& b) {
    return a.ts < b.ts;
}

void sortByTime(vector<WarehouseData>& data) {
    sort(data.begin(), data.end(), compareByTime);
}

// Функция для подсчета текущего остатка по SKU
int currentBalance(const vector<WarehouseData>& data, const string& sku) {
    int balance = 0;
    for (const auto& item : data) {
        if (item.sku == sku) {
            if (item.movement == "in") balance += item.qty;
            else if (item.movement == "out") balance -= item.qty;
        }
    }
    return balance;
}

// Функция для проверки валидности данных
bool isValidData(const WarehouseData& item, const vector<WarehouseData>& existingData) {
    if (item.sku.empty()) return false;
    if (!isValidISOTimestamp(item.ts)) {
        return false;
    }
    if (item.movement != "in" && item.movement != "out") {
        return false;
    }
    if (item.qty <= 0) {
        return false;
    }

    if (item.movement == "out") {
        int current_balance = currentBalance(existingData, item.sku);
        if (item.qty > current_balance) {
            return false;
        }
    }

    return true;
}

// Функция-компаратор для сортировки балансов
bool compareBalancesDesc(const pair<string, int>& a, const pair<string, int>& b) {
    return a.second > b.second;
}

// Функция для генерации файлов
void generateMultipleJSONFiles(int count) {
    cout << "Генерация " << count << " JSON файлов в текущей директории..." << endl;

    auto start_time = chrono::high_resolution_clock::now();
    srand(static_cast<unsigned int>(time(nullptr)));

    int valid_count = 0;
    int invalid_count = 0;
    int empty_count = 0;
    map<string, int> current_balances;

    for (int i = 0; i < count; ++i) {
        string filename = "data_" + to_string(i) + ".json";
        ofstream file(filename);

        if (!file.is_open()) {
            cerr << "Ошибка создания файла: " << filename << endl;
            continue;
        }

        int file_type = rand() % 100 + 1;

        if (file_type <= 60) {
            string sku = "SKU-" + to_string(rand() % 100 + 1);
            string movement;

            if (current_balances.find(sku) == current_balances.end() || current_balances[sku] == 0) {
                movement = "in";
            }
            else {
                movement = (rand() % 2 == 0) ? "in" : "out";
            }

            int qty = rand() % 1000 + 1;

            if (movement == "out") {
                int max_qty = min(qty, current_balances[sku]);
                if (max_qty <= 0) {
                    movement = "in";
                }
                else {
                    qty = max_qty;
                }
            }

            char time_buffer[20];
            snprintf(time_buffer, sizeof(time_buffer), "%04d-%02d-%02dT%02d:%02d:%02d",
                2024, rand() % 12 + 1, rand() % 28 + 1,
                rand() % 24, rand() % 60, rand() % 60);
            string ts = time_buffer;

            if (movement == "in") {
                current_balances[sku] += qty;
            }
            else {
                current_balances[sku] -= qty;
            }

            file << "[";
            file << "{\"sku\":\"" << sku << "\",";
            file << "\"ts\":\"" << ts << "\",";
            file << "\"movement\":\"" << movement << "\",";
            file << "\"qty\":" << qty;
            file << "}";
            file << "]";

            valid_count++;
        }
        else if (file_type <= 90) {
            int invalid_type = rand() % 4;
            file << "[";
            file << "{";

            switch (invalid_type) {
            case 0:
                file << "\"sku\":\"\",";
                file << "\"ts\":\"2024-01-01T00:00:00\",";
                file << "\"movement\":\"in\",";
                file << "\"qty\":100";
                break;
            case 1:
                file << "\"sku\":\"SKU-" << (rand() % 100 + 1) << "\",";
                file << "\"ts\":\"invalid-time\",";
                file << "\"movement\":\"out\",";
                file << "\"qty\":200";
                break;
            case 2:
                file << "\"sku\":\"SKU-" << (rand() % 100 + 1) << "\",";
                file << "\"ts\":\"2024-01-01T00:00:00\",";
                file << "\"movement\":\"invalid\",";
                file << "\"qty\":300";
                break;
            case 3:
                file << "\"sku\":\"SKU-" << (rand() % 100 + 1) << "\",";
                file << "\"ts\":\"2024-01-01T00:00:00\",";
                file << "\"movement\":\"in\",";
                file << "\"qty\":" << -(rand() % 1000 + 1);
                break;
            }

            file << "}";
            file << "]";
            invalid_count++;
        }
        else {
            int empty_type = rand() % 2;
            if (empty_type == 0) {
                file << "";
            }
            else {
                file << "[]";
            }
            empty_count++;
        }

        file.close();

        if ((i + 1) % 1000 == 0 || i == count - 1) {
            cout << "Сгенерировано " << (i + 1) << " из " << count << " файлов" << endl;
        }
    }

    auto end_time = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);

    cout << "\n=== СТАТИСТИКА ГЕНЕРАЦИИ ===" << endl;
    cout << "Валидных файлов: " << valid_count << " (" << fixed << setprecision(1)
        << (valid_count * 100.0 / count) << "%)" << endl;
    cout << "Невалидных файлов: " << invalid_count << " (" << fixed << setprecision(1)
        << (invalid_count * 100.0 / count) << "%)" << endl;
    cout << "Пустых файлов: " << empty_count << " (" << fixed << setprecision(1)
        << (empty_count * 100.0 / count) << "%)" << endl;
    cout << "Всего создано файлов: " << count << endl;
    cout << "Время выполнения: " << duration.count() << " мс" << endl;
    if (count > 0) {
        cout << "Среднее время на файл: " << fixed << setprecision(2)
            << (duration.count() / (double)count) << " мс" << endl;
    }

    if (count > 0) {
        cout << "\nПример файла (data_0.json): ";
        ifstream sample("data_0.json");
        if (sample.is_open()) {
            string content;
            getline(sample, content);
            cout << content << endl;
            sample.close();
        }
    }
}

// Простая функция для поиска последнего файла
int findLastFileIndexSimple() {
    // Ищем с конца (более эффективно чем с начала)
    int max_files_to_check = 100000;
    for (int i = max_files_to_check; i >= 0; i--) {
        string filename = "data_" + to_string(i) + ".json";
        ifstream file(filename);
        if (file.is_open()) {
            file.close();
            return i;
        }
    }
    return -1;
}

// Оптимизированная функция догенерации
void generateAdditionalFilesOptimized(int start_index, int count) {
    if (count <= 0) {
        cout << "Количество файлов должно быть больше 0!" << endl;
        return;
    }

    cout << "Догенерация " << count << " файлов (data_" << start_index << ".json - data_" << (start_index + count - 1) << ".json)..." << endl;

    auto start_time = chrono::high_resolution_clock::now();
    srand(static_cast<unsigned int>(time(nullptr)));

    int valid = 0, invalid = 0, empty = 0;
    map<string, int> local_balances;

    char time_buffer[30];

    for (int i = 0; i < count; i++) {
        int file_num = start_index + i;
        string filename = "data_" + to_string(file_num) + ".json";
        ofstream file(filename);

        if (!file.is_open()) {
            cerr << "Ошибка создания файла: " << filename << endl;
            continue;
        }

        int file_type = rand() % 100;

        if (file_type < 60) {  // Валидный файл (60%)
            string sku = "SKU-" + to_string(rand() % 100 + 1);
            string movement;

            // Определяем движение
            if (local_balances[sku] <= 0 || (rand() % 2 == 0)) {
                movement = "in";
            }
            else {
                movement = "out";
            }

            int qty = rand() % 1000 + 1;

            // Для расхода корректируем количество
            if (movement == "out") {
                qty = min(qty, local_balances[sku]);
                if (qty <= 0) {
                    movement = "in";
                    qty = rand() % 1000 + 1;
                }
            }

            // Обновляем локальный баланс
            if (movement == "in") {
                local_balances[sku] += qty;
            }
            else {
                local_balances[sku] -= qty;
            }

            // Форматирование времени
            snprintf(time_buffer, sizeof(time_buffer),
                "2024-%02d-%02dT%02d:%02d:%02d",
                rand() % 12 + 1,
                rand() % 28 + 1,
                rand() % 24,
                rand() % 60,
                rand() % 60);

            // Быстрая запись в файл
            file << "[{\"sku\":\"" << sku
                << "\",\"ts\":\"" << time_buffer
                << "\",\"movement\":\"" << movement
                << "\",\"qty\":" << qty << "}]";

            valid++;

        }
        else if (file_type < 90) {  // Невалидный файл (30%)
            int invalid_type = rand() % 4;

            switch (invalid_type) {
            case 0:
                file << "[{\"sku\":\"\",\"ts\":\"2024-01-01T00:00:00\",\"movement\":\"in\",\"qty\":100}]";
                break;
            case 1:
                file << "[{\"sku\":\"SKU-" << (rand() % 100 + 1)
                    << "\",\"ts\":\"invalid-time\",\"movement\":\"out\",\"qty\":200}]";
                break;
            case 2:
                file << "[{\"sku\":\"SKU-" << (rand() % 100 + 1)
                    << "\",\"ts\":\"2024-01-01T00:00:00\",\"movement\":\"invalid\",\"qty\":300}]";
                break;
            case 3:
                file << "[{\"sku\":\"SKU-" << (rand() % 100 + 1)
                    << "\",\"ts\":\"2024-01-01T00:00:00\",\"movement\":\"in\",\"qty\":"
                    << -(rand() % 1000 + 1) << "}]";
                break;
            }

            invalid++;

        }
        else {  // Пустой файл (10%)
            if (rand() % 2 == 0) {
                file << "";
            }
            else {
                file << "[]";
            }
            empty++;
        }

        file.close();

        // Прогресс-бар для больших партий
        if (count > 1000 && (i + 1) % 1000 == 0) {
            cout << "  Создано " << (i + 1) << "/" << count << " файлов..." << endl;
        }
    }

    auto end_time = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);
    int total = valid + invalid + empty;

    cout << "\n=== РЕЗУЛЬТАТЫ ДОГЕНЕРАЦИИ ===" << endl;
    cout << "Всего создано: " << total << " файлов" << endl;
    cout << "Валидных: " << valid << " (" << fixed << setprecision(1)
        << (valid * 100.0 / total) << "%)" << endl;
    cout << "Невалидных: " << invalid << " (" << fixed << setprecision(1)
        << (invalid * 100.0 / total) << "%)" << endl;
    cout << "Пустых: " << empty << " (" << fixed << setprecision(1)
        << (empty * 100.0 / total) << "%)" << endl;
    cout << "Время выполнения: " << duration.count() << " мс" << endl;
    if (total > 0) {
        cout << "Среднее время на файл: " << fixed << setprecision(2)
            << (duration.count() / (double)total) << " мс" << endl;
        cout << "Скорость: " << fixed << setprecision(1)
            << (total * 1000.0 / duration.count()) << " файлов/сек" << endl;
    }
}

// Функция для чтения множества JSON файлов
bool readMultipleJSONFiles(vector<WarehouseData>& data, int max_files = 0, int start_index = 0) {
    if (max_files > 0) {
        cout << "Чтение JSON файлов с data_" << start_index << ".json по data_" << (start_index + max_files - 1) << ".json..." << endl;
    }
    else {
        cout << "Чтение JSON файлов начиная с data_" << start_index << ".json..." << endl;
    }

    int processed_count = 0;
    int valid_count = 0;
    int invalid_count = 0;
    auto start_time = chrono::high_resolution_clock::now();

    int end_index = (max_files > 0) ? (start_index + max_files) : INT_MAX;

    for (int i = start_index; i < end_index; ++i) {
        string filename = "data_" + to_string(i) + ".json";
        ifstream file(filename);

        if (!file.is_open()) {
            if (max_files == 0) {
                int missing_count = 0;
                for (int j = i + 1; j < i + 10; ++j) {
                    string next_file = "data_" + to_string(j) + ".json";
                    ifstream test(next_file);
                    if (test.is_open()) {
                        test.close();
                        break;
                    }
                    missing_count++;
                }
                if (missing_count >= 9) {
                    break;
                }
            }
            invalid_count++;
            continue;
        }

        stringstream buffer;
        buffer << file.rdbuf();
        string json_content = buffer.str();
        file.close();

        processed_count++;

        if (json_content.empty()) {
            invalid_count++;
            continue;
        }

        if (json_content[0] != '[' || json_content[json_content.size() - 1] != ']') {
            invalid_count++;
            continue;
        }

        size_t start = json_content.find('{');
        size_t end = json_content.rfind('}');
        if (start == string::npos || end == string::npos || start >= end) {
            invalid_count++;
            continue;
        }

        string obj_content = json_content.substr(start, end - start + 1);
        WarehouseData item;

        size_t sku_pos = obj_content.find("\"sku\":\"");
        if (sku_pos != string::npos) {
            size_t sku_end = obj_content.find("\"", sku_pos + 7);
            if (sku_end != string::npos) {
                item.sku = obj_content.substr(sku_pos + 7, sku_end - (sku_pos + 7));
            }
        }

        size_t ts_pos = obj_content.find("\"ts\":\"");
        if (ts_pos != string::npos) {
            size_t ts_end = obj_content.find("\"", ts_pos + 6);
            if (ts_end != string::npos) {
                item.ts = obj_content.substr(ts_pos + 6, ts_end - (ts_pos + 6));
            }
        }

        size_t movement_pos = obj_content.find("\"movement\":\"");
        if (movement_pos != string::npos) {
            size_t movement_end = obj_content.find("\"", movement_pos + 12);
            if (movement_end != string::npos) {
                item.movement = obj_content.substr(movement_pos + 12, movement_end - (movement_pos + 12));
            }
        }

        size_t qty_pos = obj_content.find("\"qty\":");
        if (qty_pos != string::npos) {
            size_t qty_end = obj_content.find_first_of(",}", qty_pos + 6);
            if (qty_end != string::npos) {
                string qty_str = obj_content.substr(qty_pos + 6, qty_end - (qty_pos + 6));
                try {
                    item.qty = stoi(qty_str);
                }
                catch (...) {
                    item.qty = 0;
                }
            }
        }

        if (isValidData(item, data)) {
            data.push_back(item);
            valid_count++;
        }
        else {
            invalid_count++;
        }

        if (processed_count % 1000 == 0) {
            cout << "Обработано " << processed_count << " файлов..." << endl;
        }
    }

    auto end_time = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);

    cout << "\n=== РЕЗУЛЬТАТЫ ЗАГРУЗКИ ===" << endl;
    if (max_files > 0) {
        cout << "Всего файлов для обработки: " << max_files << endl;
    }
    cout << "Обработано файлов: " << processed_count << endl;
    cout << "Валидных записей: " << valid_count << endl;
    cout << "Невалидных/пустых файлов: " << invalid_count << endl;
    cout << "Время загрузки: " << duration.count() << " мс" << endl;
    if (valid_count > 0) {
        cout << "Среднее время на валидную запись: " << fixed << setprecision(2)
            << (duration.count() / (double)valid_count) << " мс" << endl;
    }

    return valid_count > 0;
}

// Функция для чтения одного JSON файла
bool readSingleJSONFile(const string& filename, vector<WarehouseData>& data) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка: Не удалось открыть файл " << filename << endl;
        return false;
    }

    cout << "Чтение файла: " << filename << endl;
    auto start_time = chrono::high_resolution_clock::now();

    stringstream buffer;
    buffer << file.rdbuf();
    string json_content = buffer.str();
    file.close();

    string json = json_content;
    json.erase(remove(json.begin(), json.end(), '\n'), json.end());
    json.erase(remove(json.begin(), json.end(), '\r'), json.end());

    string cleaned_json;
    bool in_string = false;
    for (char c : json) {
        if (c == '\"') in_string = !in_string;
        if (!in_string && c == ' ') continue;
        cleaned_json += c;
    }

    if (cleaned_json.empty() || cleaned_json[0] != '[' || cleaned_json[cleaned_json.size() - 1] != ']') {
        cerr << "Ошибка: Файл должен содержать JSON массив" << endl;
        return false;
    }

    string content = cleaned_json.substr(1, cleaned_json.size() - 2);
    vector<string> objects;
    int brace_count = 0;
    string current_object;

    for (char c : content) {
        if (c == '{') {
            brace_count++;
            if (brace_count == 1) {
                current_object = "{";
                continue;
            }
        }

        if (brace_count > 0) {
            current_object += c;
        }

        if (c == '}') {
            brace_count--;
            if (brace_count == 0) {
                objects.push_back(current_object);
                current_object.clear();
            }
        }
    }

    int valid_count = 0;
    int invalid_count = 0;

    regex sku_pattern("\"sku\":\"([^\"]+)\"");
    regex ts_pattern("\"ts\":\"([^\"]+)\"");
    regex movement_pattern("\"movement\":\"([^\"]+)\"");
    regex qty_pattern("\"qty\":(\\d+)");

    for (const string& obj : objects) {
        WarehouseData item;
        smatch match;

        if (regex_search(obj, match, sku_pattern) && match.size() > 1) {
            item.sku = match[1];
        }

        if (regex_search(obj, match, ts_pattern) && match.size() > 1) {
            item.ts = match[1];
        }

        if (regex_search(obj, match, movement_pattern) && match.size() > 1) {
            item.movement = match[1];
        }

        if (regex_search(obj, match, qty_pattern) && match.size() > 1) {
            try {
                item.qty = stoi(match[1]);
            }
            catch (...) {
                item.qty = 0;
            }
        }

        if (isValidData(item, data)) {
            data.push_back(item);
            valid_count++;
        }
        else {
            invalid_count++;
        }
    }

    auto end_time = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);

    cout << "Загружено " << valid_count << " валидных записей" << endl;
    if (invalid_count > 0) {
        cout << "Пропущено " << invalid_count << " невалидных записей" << endl;
    }
    cout << "Время чтения файла: " << duration.count() << " мс" << endl;
    if (valid_count > 0) {
        cout << "Среднее время на запись: " << fixed << setprecision(2)
            << (duration.count() / (double)valid_count) << " мс" << endl;
    }

    return valid_count > 0;
}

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
void getTopBalances(const vector<WarehouseData>& data, int topSize = 5) {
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
        cout << setw(2) << (i + 1) << ". " << setw(15) << left << sortedBalances[i].first << " : " << setw(6) << right << sortedBalances[i].second << endl;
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
            cout << setw(3) << (i + 1) << ". " << sorted_data[i].ts << " - " << setw(10) << left << sorted_data[i].sku << " [" << (sorted_data[i].movement == "in" ? "+" : "-")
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

    getTopBalances(data, min(10, (int)balances.size()));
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
            int test_count = min(10, (int)sku_vector.size());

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

// Функция для создания тестового файла
void createTestFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Не удалось создать тестовый файл: " << filename << endl;
        return;
    }

    file << "[\n";
    file << "    {\n";
    file << "        \"sku\": \"BOLT-M6\",\n";
    file << "        \"ts\": \"2025-09-01T10:00:00\",\n";
    file << "        \"movement\": \"in\",\n";
    file << "        \"qty\": 500\n";
    file << "    },\n";
    file << "    {\n";
    file << "        \"sku\": \"BOLT-M6\",\n";
    file << "        \"ts\": \"2025-09-05T12:00:00\",\n";
    file << "        \"movement\": \"out\",\n";
    file << "        \"qty\": 120\n";
    file << "    },\n";
    file << "    {\n";
    file << "        \"sku\": \"NAIL-20\",\n";
    file << "        \"ts\": \"2025-09-02T09:30:00\",\n";
    file << "        \"movement\": \"in\",\n";
    file << "        \"qty\": 1000\n";
    file << "    },\n";
    file << "    {\n";
    file << "        \"sku\": \"SCREW-30\",\n";
    file << "        \"ts\": \"2025-09-03T14:15:00\",\n";
    file << "        \"movement\": \"in\",\n";
    file << "        \"qty\": 300\n";
    file << "    },\n";
    file << "    {\n";
    file << "        \"sku\": \"SCREW-30\",\n";
    file << "        \"ts\": \"2025-09-04T16:45:00\",\n";
    file << "        \"movement\": \"out\",\n";
    file << "        \"qty\": 50\n";
    file << "    },\n";
    file << "    {\n";
    file << "        \"sku\": \"BOLT-M8\",\n";
    file << "        \"ts\": \"2025-09-06T11:20:00\",\n";
    file << "        \"movement\": \"in\",\n";
    file << "        \"qty\": 750\n";
    file << "    },\n";
    file << "    {\n";
    file << "        \"sku\": \"NAIL-20\",\n";
    file << "        \"ts\": \"2025-09-07T13:10:00\",\n";
    file << "        \"movement\": \"out\",\n";
    file << "        \"qty\": 200\n";
    file << "    },\n";
    file << "    {\n";
    file << "        \"sku\": \"WASHER-10\",\n";
    file << "        \"ts\": \"2025-09-08T09:00:00\",\n";
    file << "        \"movement\": \"in\",\n";
    file << "        \"qty\": 1200\n";
    file << "    },\n";
    file << "    {\n";
    file << "        \"sku\": \"BOLT-M6\",\n";
    file << "        \"ts\": \"2025-09-09T15:30:00\",\n";
    file << "        \"movement\": \"out\",\n";
    file << "        \"qty\": 80\n";
    file << "    },\n";
    file << "    {\n";
    file << "        \"sku\": \"SCREW-30\",\n";
    file << "        \"ts\": \"2025-09-10T10:45:00\",\n";
    file << "        \"movement\": \"out\",\n";
    file << "        \"qty\": 100\n";
    file << "    }\n";
    file << "]\n";

    file.close();
    cout << "Создан тестовый файл: " << filename << endl;
}

// Функция для интерактивного режима
void interactiveMode() {
    vector<WarehouseData> data;
    string input;

    while (true) {
        cout << "\n=== СИСТЕМА УЧЕТА СКЛАДСКИХ ОСТАТКОВ ===" << endl;
        cout << "1. Загрузить данные из файла" << endl;
        cout << "2. Сгенерировать тестовые данные" << endl;
        cout << "3. Догенерировать дополнительные файлы" << endl;
        cout << "4. Загрузить сгенерированные файлы" << endl;
        cout << "5. Поиск по SKU" << endl;
        cout << "6. Показать полную сводку" << endl;
        cout << "7. Тест производительности" << endl;
        cout << "8. Выход" << endl;
        cout << "\nВыберите действие (1-8): ";

        getline(cin, input);

        if (input == "1") {
            cout << "Введите имя файла (или нажмите Enter для data.json): ";
            string filename;
            getline(cin, filename);
            if (filename.empty()) filename = "data.json";

            ifstream test_file(filename);
            if (!test_file.is_open()) {
                cout << "Файл " << filename << " не найден. Создать тестовый файл? (y/n): ";
                string create;
                getline(cin, create);
                if (create == "y" || create == "Y") {
                    createTestFile(filename);
                }
                else {
                    continue;
                }
            }
            test_file.close();

            data.clear();
            cout << "\n=== ЗАГРУЗКА ФАЙЛА: " << filename << " ===" << endl;

            if (readSingleJSONFile(filename, data)) {
                cout << "\n✓ Данные успешно загружены из файла!" << endl;

                if (!data.empty()) {
                    cout << "\n=== ИНФОРМАЦИЯ О ЗАГРУЖЕННЫХ ДАННЫХ ===" << endl;
                    cout << "Всего записей в файле: " << data.size() << endl;

                    if (data.size() > 0) {
                        cout << "\nПервая запись в файле:" << endl;
                        cout << "  SKU: " << data[0].sku << endl;
                        cout << "  Время: " << data[0].ts << endl;
                        cout << "  Операция: " << (data[0].movement == "in" ? "ПРИХОД" : "РАСХОД") << endl;
                        cout << "  Количество: " << data[0].qty << " ед." << endl;
                    }

                    if (data.size() >= 2) {
                        vector<WarehouseData> sorted = data;
                        sortByTime(sorted);
                        cout << "Период данных: с " << sorted[0].ts
                            << " по " << sorted.back().ts << endl;
                    }
                }
                else {
                    cout << "Файл не содержит валидных записей." << endl;
                }
            }
            else {
                cout << "Ошибка при загрузке файла!" << endl;
            }
        }
        else if (input == "2") {
            cout << "Сколько файлов сгенерировать? ";
            string count_str;
            getline(cin, count_str);
            try {
                int count = stoi(count_str);
                generateMultipleJSONFiles(count);

                cout << "\n=== АВТОМАТИЧЕСКАЯ ЗАГРУЗКА СГЕНЕРИРОВАННЫХ ФАЙЛОВ ===" << endl;
                data.clear();
                if (readMultipleJSONFiles(data, count)) {
                    cout << "\nСтатистика по всем сгенерированным файлам:" << endl;
                    showFullSummary(data);
                }
                else {
                    cout << "Не удалось загрузить сгенерированные файлы для анализа." << endl;
                }
            }
            catch (...) {
                cout << "Некорректное число!" << endl;
            }
        }
        else if (input == "3") {
            cout << "=== ДОГЕНЕРАЦИЯ ФАЙЛОВ ===" << endl;

            // Находим последний файл
            int last_index = findLastFileIndexSimple();
            if (last_index == -1) {
                cout << "Не найдено сгенерированных файлов." << endl;
                cout << "Сначала используйте опцию 2 для генерации файлов." << endl;
                continue;
            }

            cout << "Найден последний файл: data_" << last_index << ".json" << endl;
            cout << "\nСколько файлов догенерировать? ";

            string count_str;
            getline(cin, count_str);

            try {
                int count = stoi(count_str);
                if (count <= 0) {
                    cout << "Количество должно быть положительным числом!" << endl;
                    continue;
                }

                int start_index = last_index + 1;
                cout << "Догенерирую файлы с " << start_index << " по "
                    << (start_index + count - 1) << "..." << endl;

                // Используем оптимизированную догенерацию
                generateAdditionalFilesOptimized(start_index, count);

                // Автоматически загружаем новые файлы
                cout << "\n=== ЗАГРУЗКА НОВЫХ ФАЙЛОВ ===" << endl;
                vector<WarehouseData> new_data;
                int new_valid_count = 0;

                // Загружаем только новые файлы
                for (int i = start_index; i < start_index + count; i++) {
                    string filename = "data_" + to_string(i) + ".json";
                    ifstream file(filename);

                    if (!file.is_open()) {
                        continue;
                    }

                    stringstream buffer;
                    buffer << file.rdbuf();
                    string json_content = buffer.str();
                    file.close();

                    if (json_content.empty()) {
                        continue;
                    }

                    if (json_content[0] != '[' || json_content[json_content.size() - 1] != ']') {
                        continue;
                    }

                    size_t start = json_content.find('{');
                    size_t end = json_content.rfind('}');
                    if (start == string::npos || end == string::npos || start >= end) {
                        continue;
                    }

                    string obj_content = json_content.substr(start, end - start + 1);
                    WarehouseData item;

                    // Парсим данные
                    size_t sku_pos = obj_content.find("\"sku\":\"");
                    if (sku_pos != string::npos) {
                        size_t sku_end = obj_content.find("\"", sku_pos + 7);
                        if (sku_end != string::npos) {
                            item.sku = obj_content.substr(sku_pos + 7, sku_end - (sku_pos + 7));
                        }
                    }

                    size_t ts_pos = obj_content.find("\"ts\":\"");
                    if (ts_pos != string::npos) {
                        size_t ts_end = obj_content.find("\"", ts_pos + 6);
                        if (ts_end != string::npos) {
                            item.ts = obj_content.substr(ts_pos + 6, ts_end - (ts_pos + 6));
                        }
                    }

                    size_t movement_pos = obj_content.find("\"movement\":\"");
                    if (movement_pos != string::npos) {
                        size_t movement_end = obj_content.find("\"", movement_pos + 12);
                        if (movement_end != string::npos) {
                            item.movement = obj_content.substr(movement_pos + 12, movement_end - (movement_pos + 12));
                        }
                    }

                    size_t qty_pos = obj_content.find("\"qty\":");
                    if (qty_pos != string::npos) {
                        size_t qty_end = obj_content.find_first_of(",}", qty_pos + 6);
                        if (qty_end != string::npos) {
                            string qty_str = obj_content.substr(qty_pos + 6, qty_end - (qty_pos + 6));
                            try {
                                item.qty = stoi(qty_str);
                            }
                            catch (...) {
                                item.qty = 0;
                            }
                        }
                    }

                    if (isValidData(item, data)) {
                        data.push_back(item);
                        new_valid_count++;
                    }
                }

                cout << "Добавлено " << new_valid_count << " новых записей." << endl;
                cout << "Всего записей в базе: " << data.size() << endl;

                // Показываем обновленную статистику
                if (new_valid_count > 0) {
                    cout << "\nОбновленная статистика:" << endl;
                    showFullSummary(data);
                }
                else {
                    cout << "Нет новых валидных данных для отображения статистики." << endl;
                }

            }
            catch (...) {
                cout << "Некорректное число!" << endl;
            }
        }
        else if (input == "4") {
            cout << "Сколько файлов загрузить (0 - все)? ";
            string count_str;
            getline(cin, count_str);
            try {
                int count = stoi(count_str);
                if (count == 0) count = 10000;

                data.clear();
                if (readMultipleJSONFiles(data, count)) {
                    cout << "\nДанные успешно загружены!" << endl;
                    showFullSummary(data);
                }
            }
            catch (...) {
                cout << "Некорректное число!" << endl;
            }
        }
        else if (input == "5") {
            if (data.empty()) {
                cout << "Сначала загрузите данные!" << endl;
            }
            else {
                cout << "Введите SKU для поиска: ";
                string sku;
                getline(cin, sku);
                showSKUInfo(data, sku);
            }
        }
        else if (input == "6") {
            if (data.empty()) {
                cout << "Сначала загрузите данные!" << endl;
            }
            else {
                showFullSummary(data);
            }
        }
        else if (input == "7") {
            if (data.empty()) {
                cout << "Сначала загрузите данные!" << endl;
            }
            else {
                benchmark(data);
            }
        }
        else if (input == "8") {
            cout << "Выход из программы..." << endl;
            break;
        }
        else {
            cout << "Некорректный выбор!" << endl;
        }
    }
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    setlocale(LC_ALL, "RUS");
#else
    setlocale(LC_ALL, "ru_RU.UTF-8");
#endif

    if (argc == 1) {
        interactiveMode();
        return 0;
    }

    return 0;
}
