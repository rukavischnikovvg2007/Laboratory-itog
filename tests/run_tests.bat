@echo off
echo ========================================
echo     САМОТЕСТЫ СИСТЕМЫ УЧЕТА СКЛАДА
echo ========================================
echo Дата: %date% Время: %time%
echo.

REM Создаем папку для логов если её нет
if not exist "..\docs" mkdir "..\docs"

REM Логируем запуск
echo === ЛОГ ТЕСТИРОВАНИЯ === > "..\docs\test_log.txt"
echo Проект: Система учета складских остатков >> "..\docs\test_log.txt"
echo Дата: %date% >> "..\docs\test_log.txt"
echo Время начала: %time% >> "..\docs\test_log.txt"
echo. >> "..\docs\test_log.txt"

echo [1] Компиляция тестов...
echo [%time%] Компиляция тестов... >> "..\docs\test_log.txt"

REM Компилируем тесты
g++ -std=c++17 -I..\src test_validation.cpp -o test_validation.exe 2>> "..\docs\test_log.txt"
if %errorlevel% neq 0 (
    echo Ошибка компиляции test_validation.cpp
    goto error
)

g++ -std=c++17 -I..\src test_json_parsing.cpp -o test_json_parsing.exe 2>> "..\docs\test_log.txt"
if %errorlevel% neq 0 (
    echo Ошибка компиляции test_json_parsing.cpp
    goto error
)

g++ -std=c++17 -I..\src test_balance.cpp -o test_balance.exe 2>> "..\docs\test_log.txt"
if %errorlevel% neq 0 (
    echo Ошибка компиляции test_balance.cpp
    goto error
)

echo.
echo [2] Запуск тестов...
echo. >> "..\docs\test_log.txt"
echo === ВЫПОЛНЕНИЕ ТЕСТОВ === >> "..\docs\test_log.txt"
echo. >> "..\docs\test_log.txt"

echo.
echo --- Тесты валидации ---
echo [%time%] Запуск test_validation.exe >> "..\docs\test_log.txt"
test_validation.exe
if %errorlevel% neq 0 (
    echo [%time%] FAIL: test_validation.exe >> "..\docs\test_log.txt"
    set validation_result=FAIL
) else (
    echo [%time%] PASS: test_validation.exe >> "..\docs\test_log.txt"
    set validation_result=PASS
)

echo.
echo --- Тесты парсинга JSON ---
echo [%time%] Запуск test_json_parsing.exe >> "..\docs\test_log.txt"
test_json_parsing.exe
if %errorlevel% neq 0 (
    echo [%time%] FAIL: test_json_parsing.exe >> "..\docs\test_log.txt"
    set json_result=FAIL
) else (
    echo [%time%] PASS: test_json_parsing.exe >> "..\docs\test_log.txt"
    set json_result=PASS
)

echo.
echo --- Тесты расчета балансов ---
echo [%time%] Запуск test_balance.exe >> "..\docs\test_log.txt"
test_balance.exe
if %errorlevel% neq 0 (
    echo [%time%] FAIL: test_balance.exe >> "..\docs\test_log.txt"
    set balance_result=FAIL
) else (
    echo [%time%] PASS: test_balance.exe >> "..\docs\test_log.txt"
    set balance_result=PASS
)

echo.
echo ========================================
echo          РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ
echo ========================================

echo. >> "..\docs\test_log.txt"
echo === ИТОГОВАЯ СТАТИСТИКА === >> "..\docs\test_log.txt"
echo. >> "..\docs\test_log.txt"

echo 1. Тесты валидации: %validation_result%
echo Тесты валидации: %validation_result% >> "..\docs\test_log.txt"

echo 2. Тесты парсинга JSON: %json_result%
echo Тесты парсинга JSON: %json_result% >> "..\docs\test_log.txt"

echo 3. Тесты расчета балансов: %balance_result%
echo Тесты расчета балансов: %balance_result% >> "..\docs\test_log.txt"

echo.
echo Результаты сохранены в docs\test_log.txt

echo. >> "..\docs\test_log.txt"
echo Время окончания: %time% >> "..\docs\test_log.txt"
echo ======================================== >> "..\docs\test_log.txt"

REM Очистка
del test_validation.exe 2>nul
del test_json_parsing.exe 2>nul
del test_balance.exe 2>nul
del test_temp*.json 2>nul

echo.
pause
goto end

:error
echo.
echo ОШИБКА ВЫПОЛНЕНИЯ ТЕСТОВ
echo Подробности в docs\test_log.txt
pause
exit /b 1

:end
exit /b 0
