/**
 * @file AudioItem.h
 * @brief Заголовочный файл абстрактного базового класса AudioItem.
 * @details Определяет интерфейс для всех аудиоэлементов каталога (песен и подкастов).
 */

#pragma once
#include <string>

/**
 * @class AudioItem
 * @brief Абстрактный базовый класс для всех аудиоэлементов каталога.
 * @details Хранит общие поля: идентификатор, название, автора и длительность.
 *          Является полиморфным базовым классом для Song и Podcast.
 *          Запрещает символ ';' в текстовых полях для корректной сериализации в CSV-формат.
 */
class AudioItem {
protected:
    int id;               ///< Уникальный идентификатор элемента
    std::string title;    ///< Название (не может быть пустым)
    std::string author;   ///< Автор/исполнитель
    int durationSeconds;  ///< Длительность в секундах

public:
    /**
     * @brief Конструктор с валидацией входных данных.
     * @param id Уникальный идентификатор элемента.
     * @param title Название (не пустое, без символа ';').
     * @param author Автор (не пустой, без символа ';').
     * @param duration Длительность в секундах (должна быть > 0).
     * @throws std::invalid_argument Если аргументы некорректны.
     */
    AudioItem(int id, const std::string& title, const std::string& author, int duration);

    virtual ~AudioItem() = default; ///< Виртуальный деструктор

    int getId() const;              ///< @return Уникальный ID элемента
    std::string getTitle() const;   ///< @return Название элемента
    std::string getAuthor() const;  ///< @return Имя автора/исполнителя
    int getDuration() const;        ///< @return Длительность в секундах

    void setTitle(const std::string& newTitle);     ///< Устанавливает новое название
    void setAuthor(const std::string& newAuthor);   ///< Устанавливает нового автора
    void setDuration(int newDuration);              ///< Устанавливает новую длительность

    /**
     * @brief Форматирует длительность в вид "ММ:СС".
     * @return Строка в формате "минуты:секунды" (например, "3:05").
     */
    std::string getFormattedDuration() const;

    /** @brief Возвращает тип элемента. */
    virtual std::string getType() const = 0;

    /** @brief Возвращает полное описание элемента для вывода в консоль. */
    virtual std::string getFullInfo() const = 0;

    /** @brief Возвращает строковое представление для сохранения в файл (CSV-формат). */
    virtual std::string toFileString() const = 0;
};