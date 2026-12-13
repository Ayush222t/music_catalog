/**
 * @file CatalogManager.h
 * @brief Заголовочный файл менеджера каталога аудиоэлементов.
 */

#pragma once
#include "AudioItem.h"
#include <vector>
#include <memory>
#include <string>

/**
 * @class CatalogManager
 * @brief Класс-менеджер для управления коллекцией аудиоэлементов.
 * @details Отвечает за добавление, удаление, поиск и сортировку элементов.
 *          Использует умные указатели std::unique_ptr для автоматического управления памятью.
 *          Автоматически генерирует уникальные ID для новых элементов.
 */
class CatalogManager {
private:
    std::vector<std::unique_ptr<AudioItem>> items; ///< Вектор указателей на элементы
    int nextId = 1; ///< Счётчик для генерации новых ID

public:
    /** @brief Добавляет готовый объект в каталог. */
    void addItem(std::unique_ptr<AudioItem> item);

    /**
     * @brief Создаёт новую песню и добавляет её в каталог.
     * @param title Название песни.
     * @param author Исполнитель.
     * @param duration Длительность в секундах.
     * @param album Название альбома.
     * @param genre Жанр музыки.
     */
    void createSong(const std::string& title, const std::string& author, int duration,
                    const std::string& album, const std::string& genre);

    /**
     * @brief Создаёт новый подкаст и добавляет его в каталог.
     * @param title Название выпуска.
     * @param author Автор/студия.
     * @param duration Длительность в секундах.
     * @param episodeNumber Номер выпуска.
     * @param topic Тема подкаста.
     */
    void createPodcast(const std::string& title, const std::string& author, int duration,
                       int episodeNumber, const std::string& topic);

    /**
     * @brief Удаляет элемент по ID.
     * @param id Идентификатор элемента.
     * @return true, если элемент найден и удалён; false иначе.
     */
    bool removeById(int id);

    /** @brief Возвращает вектор сырых указателей на все элементы каталога. */
    std::vector<const AudioItem*> getAllItems() const;

    /**
     * @brief Поиск по имени автора (частичное совпадение).
     * @param authorQuery Строка для поиска.
     * @return Вектор указателей на найденные элементы.
     */
    std::vector<const AudioItem*> searchByAuthor(const std::string& authorQuery) const;

    /**
     * @brief Поиск по названию (частичное совпадение).
     * @param titleQuery Строка для поиска.
     * @return Вектор указателей на найденные элементы.
     */
    std::vector<const AudioItem*> searchByTitle(const std::string& titleQuery) const;

    void sortByDuration(); ///< Сортировка по возрастанию длительности
    void sortByTitle();    ///< Сортировка по алфавиту (название)
    void clear();          ///< Полная очистка каталога
};