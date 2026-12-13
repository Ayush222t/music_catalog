cmake_minimum_required(VERSION 3.10)
project(MusicCatalog VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
else()
    add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

set(SOURCES
    AudioItem.cpp
    Song.cpp
    Podcast.cpp
    CatalogManager.cpp
    FileStorage.cpp
    ConsoleUI.cpp
)

add_library(music_catalog_lib ${SOURCES})
target_include_directories(music_catalog_lib PUBLIC ${CMAKE_SOURCE_DIR})

add_executable(music_catalog main.cpp)
target_link_libraries(music_catalog PRIVATE music_catalog_lib)

enable_testing()
add_subdirectory(tests)