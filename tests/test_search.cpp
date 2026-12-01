#include "Search.h"
#include <iostream>

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::cout << "FAIL line " << __LINE__ << ": " #cond "\n"; ++failures; } } while (0)

static Song makeSong(const std::string& id, const std::string& name, const std::string& artist)
{
    Song s;
    s.track_id = id;
    s.track_name = name;
    s.artists = artist;
    return s;
}

int main()
{
    std::vector<Song> songs = {
        makeSong("1", "Eye of the Tiger", "Survivor"),
        makeSong("2", "Don't Stop Believin'", "Journey"),
        makeSong("3", "Don't Stop Me Now", "Queen"),
        makeSong("4", "Bohemian Rhapsody", "Queen"),
        makeSong("1", "Eye of the Tiger", "Survivor"),
    };

    CHECK(searchSongs(songs, "eye tiger").size() == 1);
    CHECK(searchSongs(songs, "EYE OF THE TIGER").size() == 1);
    CHECK(searchSongs(songs, "stop").size() == 2);
    CHECK(searchSongs(songs, "queen").size() == 2);
    CHECK(searchSongs(songs, "stop queen").size() == 1);
    CHECK(searchSongs(songs, "journey").size() == 1);
    CHECK(searchSongs(songs, "zzz").empty());
    CHECK(searchSongs(songs, "").empty());
    CHECK(searchSongs(songs, "   ").empty());
    CHECK(searchSongs(songs, "queen", 1).size() == 1);
    CHECK(searchSongs({}, "tiger").empty());

    auto r = searchSongs(songs, "bohemian");
    CHECK(r.size() == 1 && r[0] == 3);

    std::cout << (failures ? "Search test failed\n" : "Search test passed\n");
    return failures ? 1 : 0;
}
