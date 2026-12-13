/**
 * @file ConsoleUI.h
 * @brief Заголовочный файл консольного пользовательского интерфейса.
 */

#pragma once
#include "CatalogManager.h"
#include "FileStorage.h"

/**
 * @class ConsoleUI
 * @brief Класс консольного пользовательского интерфейса.
 * @details Реализует интерактивное меню для работы с каталогом.
 *          Делегирует бизнес-логику CatalogManager, а работу с файлом — FileStorage.
 */
class ConsoleUI {
private:
    CatalogManager& catalog; ///< Ссылка на менеджер каталога
    FileStorage& storage;    ///< Ссылка на хранилище

    void printMenu() const;  ///< Выводит главное меню
    void handleShowAll() const;         ///< Обработчик: показать весь каталог
    void handleAddSong();               ///< Обработчик: добавить песню
    void handleAddPodcast();            ///< Обработчик: добавить подкаст
    void handleSearchByAuthor() const;  ///< Обработчик: поиск по автору
    void handleSearchByTitle() const;   ///< Обработчик: поиск по названию
    void handleSort();                  ///< Обработчик: сортировка
    void handleRemove();                ///< Обработчик: удаление по ID

    /**
     * @brief Считывает целое число с проверкой ввода.
     * @param prompt Текст приглашения.
     * @return Введённое целое число.
     */
    int readInt(const std::string& prompt) const;

    /**
     * @brief Считывает строку с клавиатуры.
     * @param prompt Текст приглашения.
     * @return Введённая строка.
     */
    std::string readString(const std::string& prompt) const;

public:
    /**
     * @brief Конструктор интерфейса.
     * @param catalog Ссылка на менеджер каталога.
     * @param storage Ссылка на хранилище.
     */
    ConsoleUI(CatalogManager& catalog, FileStorage& storage);

    /** @brief Запускает главный цикл программы. */
    void run();
};