#include "Podcast.h"
#include <stdexcept>

Podcast::Podcast(int id, const std::string& title, const std::string& author, int duration,
                 int episodeNumber, const std::string& topic)
    : AudioItem(id, title, author, duration) {
    setEpisodeNumber(episodeNumber);
    setTopic(topic);
}

int Podcast::getEpisodeNumber() const { return episodeNumber; }
std::string Podcast::getTopic() const { return topic; }

void Podcast::setEpisodeNumber(int newEpisode) {
    if (newEpisode <= 0) {
        throw std::invalid_argument("Номер выпуска должен быть положительным");
    }
    episodeNumber = newEpisode;
}

void Podcast::setTopic(const std::string& newTopic) {
    if (newTopic.find(';') != std::string::npos) {
        throw std::invalid_argument("Тема не должна содержать символ ';'");
    }
    topic = newTopic.empty() ? "Общая тема" : newTopic;
}

std::string Podcast::getType() const {
    return "PODCAST";
}

std::string Podcast::getFullInfo() const {
    return "[Подкаст] ID: " + std::to_string(id) + " | " + author + " - " + title +
           " (Выпуск #" + std::to_string(episodeNumber) + ") | Тема: " + topic +
           " | Длительность: " + getFormattedDuration();
}

std::string Podcast::toFileString() const {
    return "PODCAST;" + std::to_string(id) + ";" + title + ";" + author + ";" +
           std::to_string(durationSeconds) + ";" + std::to_string(episodeNumber) + ";" + topic;
}
