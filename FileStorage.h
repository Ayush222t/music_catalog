/**
 * @file FileStorage.h
 * @brief Заголовочный файл класса FileStorage для работы с файлом базы данных.
 */

#pragma once
#include "CatalogManager.h"
#include <string>
#include <vector>

/**
 * @class FileStorage
 * @brief Класс для сохранения и загрузки каталога аудиоэлементов из текстового файла.
 * @details Использует CSV-формат с разделителем ';'.
 *          Первая колонка — тип элемента (SONG/PODCAST), далее — поля в порядке объявления.
 */
class FileStorage {
private:
    std::string filename; ///< Путь к файлу базы данных

    /**
     * @brief Разделяет строку по символу-разделителю.
     * @param line Исходная строка.
     * @param delimiter Символ-разделитель.
     * @return Вектор подстрок.
     */
    std::vector<std::string> splitString(const std::string& line, char delimiter) const;

public:
    /**
     * @brief Конструктор.
     * @param filename Путь к файлу базы данных.
     */
    FileStorage(const std::string& filename);

    /**
     * @brief Сохраняет каталог в файл.
     * @param catalog Ссылка на менеджер каталога.
     * @return true при успешном сохранении.
     */
    bool saveCatalog(const CatalogManager& catalog) const;

    /**
     * @brief Загружает каталог из файла.
     * @param catalog Ссылка на менеджер каталога (очищается перед загрузкой).
     * @return true, если файл найден и загружен; false если файл отсутствует.
     */
    bool loadCatalog(CatalogManager& catalog) const;
};