#include "file_operations.h"
#include "validation.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <regex>
#include <cstdlib>
#include <ctime>
#include <random>
#include <climits>
#include <iomanip>
#include <algorithm>

using namespace std;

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

    cout << "Догенерация " << count << " файлов (data_" << start_index
        << ".json - data_" << (start_index + count - 1) << ".json)..." << endl;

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
        cout << "Чтение JSON файлов с data_" << start_index << ".json по data_"
            << (start_index + max_files - 1) << ".json..." << endl;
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
