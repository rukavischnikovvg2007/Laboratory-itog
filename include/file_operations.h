#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

#include <string>
#include <vector>
#include "structures.h"

// Генерация файлов
void generateMultipleJSONFiles(int count);
int findLastFileIndexSimple();
void generateAdditionalFilesOptimized(int start_index, int count);

// Чтение файлов
bool readMultipleJSONFiles(std::vector<WarehouseData>& data, int max_files = 0, int start_index = 0);
bool readSingleJSONFile(const std::string& filename, std::vector<WarehouseData>& data);

// Создание тестового файла
void createTestFile(const std::string& filename);

#endif 
