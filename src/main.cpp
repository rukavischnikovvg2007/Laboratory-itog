#include <iostream>
#include <clocale>
#include "ui.h"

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
