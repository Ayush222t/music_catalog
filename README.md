# Музыкальный каталог (Music Catalog)
Консольное приложение на C++17 для управления каталогом песен и подкастов.
Поддерживает добавление, удаление, поиск, сортировку и сохранение данных в файл.

## Возможности

Добавление песен (с указанием альбома и жанра)
Добавление подкастов (с номером выпуска и темой)
Поиск по исполнителю/автору и по названию
Сортировка по длительности и по алфавиту
Удаление записей по ID
Сохранение и загрузка базы данных из CSV-файла
Валидация входных данных

## Технологии

C++17 — стандарт языка (STL, smart pointers, lambdas)
CMake — кроссплатформенная система сборки
GoogleTest — unit-тестирование (10 тестов)
Doxygen — автоматическая генерация документации
MinGW (GCC 15.2) — компилятор на Windows

## Структура проекта
music_catalog/
    AudioItem.h / .cpp — абстрактный базовый класс
    Song.h / .cpp — класс песни (наследник AudioItem)
    Podcast.h / .cpp — класс подкаста (наследник AudioItem)
    CatalogManager.h / .cpp — бизнес-логика (CRUD, поиск, сортировка)
    FileStorage.h / .cpp — сохранение/загрузка в CSV-файл
    ConsoleUI.h / .cpp — консольный интерфейс (меню)
    main.cpp — точка входа
    tests/
        test_catalog.cpp — unit-тесты GoogleTest
    CMakeLists.txt — конфигурация сборки
    Doxyfile — конфигурация Doxygen
    README.md

## Установка зависимостей

### Windows
scoop install mingw
scoop install cmake
scoop install doxygen
scoop install git

### Сборка (Windows)
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
.\music_catalog.exe

### Cборка (Linux, macOS)
mkdir build && cd build
cmake ..
make
./music_catalog

### Тесты
.\tests\catalog_tests.exe

### Документация doxygen
doxygen
start docs\html\index.html