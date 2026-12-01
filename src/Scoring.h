#pragma once
#include <string>
#include <vector>
#include "Song.h"
#include "MergeSort.h"

struct ScoreOptions
{
    std::vector<bool> useFeature = std::vector<bool>(FEAT_COUNT, true);

    std::string genre;
};

std::vector<float> buildProfile(const std::vector<Song>& songs, const std::vector<int>& chosen);

// lower score = more similar
float songDistance(const Song& song, const std::vector<float>& profile, const ScoreOptions& options);

std::vector<SongScore> scoreSongs(const std::vector<Song>& songs, const std::vector<int>& chosen,
                                  const ScoreOptions& options);
