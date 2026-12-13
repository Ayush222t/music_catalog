/**
 * @file Podcast.h
 * @brief Заголовочный файл класса Podcast (подкаст).
 */

#pragma once
#include "AudioItem.h"
#include <string>

/**
 * @class Podcast
 * @brief Класс, представляющий выпуск подкаста в каталоге.
 * @details Наследуется от AudioItem. Добавляет поля "номер выпуска" и "тема".
 *          При пустой теме автоматически устанавливает значение "Общая тема".
 */
class Podcast : public AudioItem {
private:
    int episodeNumber;  ///< Номер выпуска
    std::string topic;  ///< Тема подкаста

public:
    /**
     * @brief Конструктор подкаста.
     * @param id Уникальный идентификатор.
     * @param title Название выпуска.
     * @param author Автор/студия.
     * @param duration Длительность в секундах.
     * @param episodeNumber Номер выпуска (> 0).
     * @param topic Тема подкаста (если пусто — "Общая тема").
     * @throws std::invalid_argument Если номер выпуска <= 0 или тема содержит ';'.
     */
    Podcast(int id, const std::string& title, const std::string& author, int duration,
            int episodeNumber, const std::string& topic);

    int getEpisodeNumber() const;  ///< @return Номер выпуска
    std::string getTopic() const;  ///< @return Тема подкаста

    void setEpisodeNumber(int newEpisode);  ///< Устанавливает номер выпуска
    void setTopic(const std::string& newTopic); ///< Устанавливает тему

    std::string getType() const override;         ///< @return "PODCAST"
    std::string getFullInfo() const override;     ///< @return Полное описание подкаста
    std::string toFileString() const override;    ///< @return CSV-строка для файла
};