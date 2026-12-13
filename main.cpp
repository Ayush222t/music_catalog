/**
 * @file main.cpp
 * @brief Точка входа в приложение "Музыкальный каталог".
 * @details Инициализирует локаль, настраивает кодировку консоли (Windows),
 *          создаёт компоненты системы и запускает пользовательский интерфейс.
 */

#ifdef _WIN32
#include <windows.h>
#endif
#include <locale>
#include "CatalogManager.h"
#include "FileStorage.h"
#include "ConsoleUI.h"

int main() {
    #ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    #else
    std::setlocale(LC_ALL, "ru_RU.UTF-8");
    #endif

    CatalogManager catalog;
    FileStorage storage("music_db.txt");
    ConsoleUI ui(catalog, storage);
    ui.run();

    return 0;
}