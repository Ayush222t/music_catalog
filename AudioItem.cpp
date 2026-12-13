#include "AudioItem.h"
#include <stdexcept>


AudioItem::AudioItem(int id, const std::string& title, const std::string& author, int duration) {
    this->id = id;
    setTitle(title);
    setAuthor(author);
    setDuration(duration);
}

int AudioItem::getId() const { return id; }
std::string AudioItem::getTitle() const { return title; }
std::string AudioItem::getAuthor() const { return author; }
int AudioItem::getDuration() const { return durationSeconds; }

void AudioItem::setTitle(const std::string& newTitle) {
    if (newTitle.empty()) {
        throw std::invalid_argument("Название не может быть пустым");
    }
    if (newTitle.find(';') != std::string::npos) {
        throw std::invalid_argument("Название не должно содержать символ ';'");
    }
    title = newTitle;
}

void AudioItem::setAuthor(const std::string& newAuthor) {
    if (newAuthor.empty()) {
        throw std::invalid_argument("Автор не может быть пустым");
    }
    if (newAuthor.find(';') != std::string::npos) {
        throw std::invalid_argument("Имя автора не должно содержать символ ';'");
    }
    author = newAuthor;
}

void AudioItem::setDuration(int newDuration) {
    if (newDuration <= 0) {
        throw std::invalid_argument("Длительность должна быть больше нуля");
    }
    durationSeconds = newDuration;
}

std::string AudioItem::getFormattedDuration() const {
    int minutes = durationSeconds / 60;
    int seconds = durationSeconds % 60;
    std::string secStr = (seconds < 10) ? "0" + std::to_string(seconds) : std::to_string(seconds);
    return std::to_string(minutes) + ":" + secStr;
}
