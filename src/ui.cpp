#include "ui.h"
#include "file_operations.h"
#include "analysis.h"
#include "validation.h"
#include "sorting.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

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
