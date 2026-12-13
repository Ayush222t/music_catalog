/**
 * @file Song.h
 * @brief Заголовочный файл класса Song (песня).
 */

#pragma once
#include "AudioItem.h"
#include <string>

/**
 * @class Song
 * @brief Класс, представляющий песню в каталоге.
 * @details Наследуется от AudioItem. Добавляет поля "альбом" и "жанр".
 *          При пустом альбоме автоматически устанавливает значение "Сингл".
 *          При пустом жанре — "Не указан".
 */
class Song : public AudioItem {
private:
    std::string album; ///< Название альбома
    std::string genre; ///< Жанр музыки

public:
    /**
     * @brief Конструктор песни.
     * @param id Уникальный идентификатор.
     * @param title Название песни.
     * @param author Исполнитель.
     * @param duration Длительность в секундах.
     * @param album Название альбома (если пусто — "Сингл").
     * @param genre Жанр (если пусто — "Не указан").
     * @throws std::invalid_argument Если альбом или жанр содержат ';'.
     */
    Song(int id, const std::string& title, const std::string& author, int duration,
         const std::string& album, const std::string& genre);

    std::string getAlbum() const;  ///< @return Название альбома
    std::string getGenre() const;  ///< @return Жанр

    void setAlbum(const std::string& newAlbum);   ///< Устанавливает альбом
    void setGenre(const std::string& newGenre);   ///< Устанавливает жанр

    std::string getType() const override;         ///< @return "SONG"
    std::string getFullInfo() const override;     ///< @return Полное описание песни
    std::string toFileString() const override;    ///< @return CSV-строка для файла
};