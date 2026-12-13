#include "Song.h"
#include <stdexcept>

Song::Song(int id, const std::string& title, const std::string& author, int duration,
           const std::string& album, const std::string& genre)
    : AudioItem(id, title, author, duration) {
    setAlbum(album);
    setGenre(genre);
}

std::string Song::getAlbum() const { return album; }
std::string Song::getGenre() const { return genre; }

void Song::setAlbum(const std::string& newAlbum) {
    if (newAlbum.find(';') != std::string::npos) {
        throw std::invalid_argument("Название альбома не должно содержать символ ';'");
    }
    album = newAlbum.empty() ? "Сингл" : newAlbum;
}

void Song::setGenre(const std::string& newGenre) {
    if (newGenre.find(';') != std::string::npos) {
        throw std::invalid_argument("Название жанра не должно содержать символ ';'");
    }
    genre = newGenre.empty() ? "Не указан" : newGenre;
}

std::string Song::getType() const {
    return "SONG";
}

std::string Song::getFullInfo() const {
    return "[Песня] ID: " + std::to_string(id) + " | " + author + " - " + title +
           " | Альбом: " + album + " | Жанр: " + genre + " | Длительность: " + getFormattedDuration();
}

std::string Song::toFileString() const {
    return "SONG;" + std::to_string(id) + ";" + title + ";" + author + ";" +
           std::to_string(durationSeconds) + ";" + album + ";" + genre;
}
