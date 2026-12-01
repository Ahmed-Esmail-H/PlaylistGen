#include "Recommender.h"
#include <iostream>

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::cout << "FAIL line " << __LINE__ << ": " #cond "\n"; ++failures; } } while (0)

static Song makeSong(const std::string& id, const std::string& genre, float value)
{
    Song s;
    s.track_id = id;
    s.track_genre = genre;
    s.scaledFeatures.assign(FEAT_COUNT, value);
    return s;
}

int main()
{
    std::vector<Song> songs = {
        makeSong("a", "pop", 0.50f),
        makeSong("b", "pop", 0.55f),
        makeSong("c", "pop", 0.90f),
        makeSong("d", "rock", 0.52f),
        makeSong("e", "rock", 0.10f),
    };

    Recommendation r = recommend(songs, {0}, ScoreOptions(), 2);
    CHECK(r.songs.size() == 2);
    CHECK(r.songs[0] == 3 && r.songs[1] == 1);
    CHECK(r.methodsMatch);
    CHECK(r.mergeSortMs >= 0 && r.heapMs >= 0);

    Recommendation big = recommend(songs, {0}, ScoreOptions(), 100);
    CHECK(big.songs.size() == 4);
    CHECK(big.methodsMatch);

    ScoreOptions rock;
    rock.genre = "rock";
    Recommendation g = recommend(songs, {0}, rock, 5);
    CHECK(g.songs.size() == 2 && g.songs[0] == 3 && g.songs[1] == 4);

    CHECK(recommend(songs, {}, ScoreOptions(), 5).songs.empty());
    CHECK(recommend(songs, {0}, ScoreOptions(), 0).songs.empty());
    CHECK(recommend({}, {0}, ScoreOptions(), 5).songs.empty());

    std::cout << (failures ? "Recommender test failed\n" : "Recommender test passed\n");
    return failures ? 1 : 0;
}
