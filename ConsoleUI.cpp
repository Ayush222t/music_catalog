#include "ConsoleUI.h"
#include <iostream>
#include <limits>
#include <exception>

ConsoleUI::ConsoleUI(CatalogManager& catalog, FileStorage& storage)
    : catalog(catalog), storage(storage) {}

void ConsoleUI::printMenu() const {
    std::cout << "       МУЗЫКАЛЬНЫЙ КАТАЛОГ\n";
    std::cout << "1. Показать весь каталог\n";
    std::cout << "2. Добавить песню\n";
    std::cout << "3. Добавить подкаст\n";
    std::cout << "4. Поиск по исполнителю/автору\n";
    std::cout << "5. Поиск по названию\n";
    std::cout << "6. Сортировка списка\n";
    std::cout << "7. Удалить запись по ID\n";
    std::cout << "8. Сохранить изменения в файл\n";
    std::cout << "0. Сохранить и выйти\n";
    std::cout << "------------------------------------\n";
}

int ConsoleUI::readInt(const std::string& prompt) const {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Ошибка: введите целое число.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string ConsoleUI::readString(const std::string& prompt) const {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    return input;
}

void ConsoleUI::handleShowAll() const {
    auto items = catalog.getAllItems();
    if (items.empty()) {
        std::cout << "Каталог пуст.\n";
        return;
    }
    std::cout << "\nВсего записей: " << items.size() << "\n";
    for (const auto* item : items) {
        std::cout << item->getFullInfo() << "\n";
    }
}

void ConsoleUI::handleAddSong() {
    try {
        std::string title = readString("Название песни: ");
        std::string author = readString("Исполнитель: ");
        int duration = readInt("Длительность (в секундах): ");
        std::string album = readString("Альбом (Enter для 'Сингл'): ");
        std::string genre = readString("Жанр: ");

        catalog.createSong(title, author, duration, album, genre);
        std::cout << "Песня успешно добавлена!\n";
    } catch (const std::exception& e) {
        std::cout << "Ошибка добавления: " << e.what() << "\n";
    }
}

void ConsoleUI::handleAddPodcast() {
    try {
        std::string title = readString("Название выпуска: ");
        std::string author = readString("Автор / Студия: ");
        int duration = readInt("Длительность (в секундах): ");
        int episode = readInt("Номер выпуска: ");
        std::string topic = readString("Тема подкаста: ");

        catalog.createPodcast(title, author, duration, episode, topic);
        std::cout << "Подкаст успешно добавлен!\n";
    } catch (const std::exception& e) {
        std::cout << "Ошибка добавления: " << e.what() << "\n";
    }
}

void ConsoleUI::handleSearchByAuthor() const {
    std::string query = readString("Введите имя автора для поиска: ");
    auto results = catalog.searchByAuthor(query);
    if (results.empty()) {
        std::cout << "Ничего не найдено.\n";
        return;
    }
    for (const auto* item : results) {
        std::cout << item->getFullInfo() << "\n";
    }
}

void ConsoleUI::handleSearchByTitle() const {
    std::string query = readString("Введите название для поиска: ");
    auto results = catalog.searchByTitle(query);
    if (results.empty()) {
        std::cout << "Ничего не найдено.\n";
        return;
    }
    for (const auto* item : results) {
        std::cout << item->getFullInfo() << "\n";
    }
}

void ConsoleUI::handleSort() {
    std::cout << "1. По длительности (от коротких к длинным)\n";
    std::cout << "2. По названию (по алфавиту)\n";
    int choice = readInt("Выберите тип сортировки: ");
    if (choice == 1) {
        catalog.sortByDuration();
        std::cout << "Отсортировано по длительности.\n";
    } else if (choice == 2) {
        catalog.sortByTitle();
        std::cout << "Отсортировано по названию.\n";
    } else {
        std::cout << "Неверный выбор.\n";
    }
}

void ConsoleUI::handleRemove() {
    int id = readInt("Введите ID записи для удаления: ");
    if (catalog.removeById(id)) {
        std::cout << "Запись удалена.\n";
    } else {
        std::cout << "Запись с таким ID не найдена.\n";
    }
}

void ConsoleUI::run() {
    if (storage.loadCatalog(catalog)) {
        std::cout << "База данных загружена из файла.\n";
    } else {
        std::cout << "Файл базы не найден. Создан новый пустой каталог.\n";
    }

    while (true) {
        printMenu();
        int choice = readInt("Выберите действие: ");

        switch (choice) {
            case 1: handleShowAll(); break;
            case 2: handleAddSong(); break;
            case 3: handleAddPodcast(); break;
            case 4: handleSearchByAuthor(); break;
            case 5: handleSearchByTitle(); break;
            case 6: handleSort(); break;
            case 7: handleRemove(); break;
            case 8:
                if (storage.saveCatalog(catalog)) std::cout << "Сохранено!\n";
                else std::cout << "Ошибка сохранения.\n";
                break;
            case 0:
                storage.saveCatalog(catalog);
                std::cout << "Данные сохранены. Выход из программы.\n";
                return;
            default:
                std::cout << "Неизвестная команда. Попробуйте снова.\n";
        }
    }
}
