#include "FileStorage.h"
#include "Song.h"
#include "Podcast.h"
#include <fstream>
#include <sstream>

FileStorage::FileStorage(const std::string& filename) : filename(filename) {}

std::vector<std::string> FileStorage::splitString(const std::string& line, char delimiter) const {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(line);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

bool FileStorage::saveCatalog(const CatalogManager& catalog) const {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        return false;
    }

    std::vector<const AudioItem*> allItems = catalog.getAllItems();
    for (size_t i = 0; i < allItems.size(); ++i) {
        outFile << allItems[i]->toFileString() << "\n";
    }

    outFile.close();
    return true;
}

bool FileStorage::loadCatalog(CatalogManager& catalog) const {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        return false;
    }

    catalog.clear();
    std::string line;

    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        std::vector<std::string> parts = splitString(line, ';');
        if (parts.size() < 7) continue;

        try {
            std::string type = parts[0];
            int id = std::stoi(parts[1]);
            std::string title = parts[2];
            std::string author = parts[3];
            int duration = std::stoi(parts[4]);

            if (type == "SONG") {
                std::string album = parts[5];
                std::string genre = parts[6];
                catalog.addItem(std::make_unique<Song>(id, title, author, duration, album, genre));
            } else if (type == "PODCAST") {
                int episode = std::stoi(parts[5]);
                std::string topic = parts[6];
                catalog.addItem(std::make_unique<Podcast>(id, title, author, duration, episode, topic));
            }
        } catch (...) {
            continue;
        }
    }
    inFile.close();
    return true;
}
