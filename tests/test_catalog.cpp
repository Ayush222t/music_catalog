#include <gtest/gtest.h>
#include "AudioItem.h"
#include "Song.h"
#include "Podcast.h"
#include "CatalogManager.h"
#include <stdexcept>

TEST(SongTest, Creation) {
    Song song(1, "Test Song", "Test Artist", 180, "Test Album", "Rock");
    
    EXPECT_EQ(song.getId(), 1);
    EXPECT_EQ(song.getTitle(), "Test Song");
    EXPECT_EQ(song.getAuthor(), "Test Artist");
    EXPECT_EQ(song.getDuration(), 180);
    EXPECT_EQ(song.getAlbum(), "Test Album");
    EXPECT_EQ(song.getGenre(), "Rock");
    EXPECT_EQ(song.getType(), "SONG");
}

TEST(SongTest, EmptyTitleThrows) {
    EXPECT_THROW(
        Song(1, "", "Artist", 180, "Album", "Rock"),
        std::invalid_argument
    );
}

TEST(SongTest, EmptyAuthorThrows) {
    EXPECT_THROW(
        Song(1, "Title", "", 180, "Album", "Rock"),
        std::invalid_argument
    );
}

TEST(SongTest, InvalidDurationThrows) {
    EXPECT_THROW(
        Song(1, "Title", "Artist", 0, "Album", "Rock"),
        std::invalid_argument
    );
    
    EXPECT_THROW(
        Song(1, "Title", "Artist", -10, "Album", "Rock"),
        std::invalid_argument
    );
}

TEST(PodcastTest, Creation) {
    Podcast podcast(1, "Test Episode", "Test Author", 3600, 5, "Technology");
    
    EXPECT_EQ(podcast.getId(), 1);
    EXPECT_EQ(podcast.getTitle(), "Test Episode");
    EXPECT_EQ(podcast.getAuthor(), "Test Author");
    EXPECT_EQ(podcast.getDuration(), 3600);
    EXPECT_EQ(podcast.getEpisodeNumber(), 5);
    EXPECT_EQ(podcast.getTopic(), "Technology");
    EXPECT_EQ(podcast.getType(), "PODCAST");
}

TEST(CatalogManagerTest, AddAndRetrieve) {
    CatalogManager catalog;
    
    catalog.createSong("Song 1", "Artist 1", 180, "Album 1", "Rock");
    catalog.createPodcast("Episode 1", "Author 1", 3600, 1, "Tech");
    
    auto items = catalog.getAllItems();
    EXPECT_EQ(items.size(), 2);
}

TEST(CatalogManagerTest, SearchByAuthor) {
    CatalogManager catalog;
    
    catalog.createSong("Song 1", "Artist A", 180, "Album 1", "Rock");
    catalog.createSong("Song 2", "Artist B", 200, "Album 2", "Pop");
    catalog.createPodcast("Episode 1", "Artist A", 3600, 1, "Tech");
    
    auto results = catalog.searchByAuthor("Artist A");
    EXPECT_EQ(results.size(), 2);
}

TEST(CatalogManagerTest, SearchByTitle) {
    CatalogManager catalog;
    
    catalog.createSong("Rock Song", "Artist 1", 180, "Album 1", "Rock");
    catalog.createSong("Pop Song", "Artist 2", 200, "Album 2", "Pop");
    
    auto results = catalog.searchByTitle("Rock");
    EXPECT_EQ(results.size(), 1);
    EXPECT_EQ(results[0]->getTitle(), "Rock Song");
}

TEST(CatalogManagerTest, RemoveById) {
    CatalogManager catalog;
    
    catalog.createSong("Song 1", "Artist 1", 180, "Album 1", "Rock");
    catalog.createSong("Song 2", "Artist 2", 200, "Album 2", "Pop");
    
    auto items = catalog.getAllItems();
    int idToRemove = items[0]->getId();
    
    bool removed = catalog.removeById(idToRemove);
    EXPECT_TRUE(removed);
    
    items = catalog.getAllItems();
    EXPECT_EQ(items.size(), 1);
}

TEST(CatalogManagerTest, SortByDuration) {
    CatalogManager catalog;
    
    catalog.createSong("Long Song", "Artist 1", 300, "Album 1", "Rock");
    catalog.createSong("Short Song", "Artist 2", 120, "Album 2", "Pop");
    catalog.createSong("Medium Song", "Artist 3", 200, "Album 3", "Jazz");
    
    catalog.sortByDuration();
    
    auto items = catalog.getAllItems();
    EXPECT_EQ(items[0]->getDuration(), 120);
    EXPECT_EQ(items[1]->getDuration(), 200);
    EXPECT_EQ(items[2]->getDuration(), 300);
}

TEST(AudioItemTest, FormattedDuration) {
    Song song(1, "Test", "Artist", 125, "Album", "Rock");
    EXPECT_EQ(song.getFormattedDuration(), "2:05");
}