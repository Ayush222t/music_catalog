#include "CatalogManager.h"
#include "Song.h"
#include "Podcast.h"
#include <algorithm>

void CatalogManager::addItem(std::unique_ptr<AudioItem> item) {
    if (item->getId() >= nextId) {
        nextId = item->getId() + 1;
    }
    items.push_back(std::move(item));
}

void CatalogManager::createSong(const std::string& title, const std::string& author, int duration,
                                const std::string& album, const std::string& genre) {
    auto song = std::make_unique<Song>(nextId++, title, author, duration, album, genre);
    items.push_back(std::move(song));
}

void CatalogManager::createPodcast(const std::string& title, const std::string& author, int duration,
                                   int episodeNumber, const std::string& topic) {
    auto podcast = std::make_unique<Podcast>(nextId++, title, author, duration, episodeNumber, topic);
    items.push_back(std::move(podcast));
}

bool CatalogManager::removeById(int id) {
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i]->getId() == id) {
            items.erase(items.begin() + i);
            return true;
        }
    }
    return false;
}

std::vector<const AudioItem*> CatalogManager::getAllItems() const {
    std::vector<const AudioItem*> result;
    for (size_t i = 0; i < items.size(); ++i) {
        result.push_back(items[i].get());
    }
    return result;
}

std::vector<const AudioItem*> CatalogManager::searchByAuthor(const std::string& authorQuery) const {
    std::vector<const AudioItem*> result;
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i]->getAuthor().find(authorQuery) != std::string::npos) {
            result.push_back(items[i].get());
        }
    }
    return result;
}

std::vector<const AudioItem*> CatalogManager::searchByTitle(const std::string& titleQuery) const {
    std::vector<const AudioItem*> result;
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i]->getTitle().find(titleQuery) != std::string::npos) {
            result.push_back(items[i].get());
        }
    }
    return result;
}

void CatalogManager::sortByDuration() {
    std::sort(items.begin(), items.end(),
        [](const std::unique_ptr<AudioItem>& a, const std::unique_ptr<AudioItem>& b) {
            return a->getDuration() < b->getDuration();
        });
}

void CatalogManager::sortByTitle() {
    std::sort(items.begin(), items.end(),
        [](const std::unique_ptr<AudioItem>& a, const std::unique_ptr<AudioItem>& b) {
            return a->getTitle() < b->getTitle();
        });
}

void CatalogManager::clear() {
    items.clear();
    nextId = 1;
}
