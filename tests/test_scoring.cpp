#include "Scoring.h"
#include <cmath>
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
        makeSong("a", "pop", 0.2f),
        makeSong("b", "pop", 0.4f),
        makeSong("c", "rock", 0.3f),
        makeSong("d", "rock", 0.9f),
        makeSong("a", "rock", 0.2f),
    };

    auto p = buildProfile(songs, {0, 1});
    CHECK(p.size() == FEAT_COUNT && std::fabs(p[0] - 0.3f) < 1e-6f);

    CHECK(buildProfile(songs, {}).empty());
    CHECK(buildProfile(songs, {-1, 99}).empty());

    ScoreOptions opt;
    auto all = scoreSongs(songs, {0}, opt);
    CHECK(all.size() == 3);
    for (auto& sc : all)
        CHECK(sc.second != 0 && sc.second != 4);

    opt.genre = "rock";
    auto rock = scoreSongs(songs, {0}, opt);
    CHECK(rock.size() == 2);
    for (auto& sc : rock)
        CHECK(songs[sc.second].track_genre == "rock");

    Song x = makeSong("x", "pop", 0.0f);
    x.scaledFeatures[FEAT_ENERGY] = 1.0f;
    std::vector<float> prof(FEAT_COUNT, 0.0f);
    ScoreOptions energyOff;
    energyOff.useFeature[FEAT_ENERGY] = false;
    CHECK(songDistance(x, prof, energyOff) == 0.0f);
    CHECK(songDistance(x, prof, ScoreOptions()) == 1.0f);

    ScoreOptions none;
    none.useFeature.assign(FEAT_COUNT, false);
    CHECK(scoreSongs(songs, {0}, none).empty());

    CHECK(scoreSongs(songs, {}, ScoreOptions()).empty());

    std::cout << (failures ? "Scoring test failed\n" : "Scoring test passed\n");
    return failures ? 1 : 0;
}
