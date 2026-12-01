#pragma once
#include <vector>
#include "Song.h"
#include "Scoring.h"

struct Recommendation
{
    std::vector<int> songs;
    double mergeSortMs = 0;
    double heapMs = 0;
    bool methodsMatch = true;
};

Recommendation recommend(const std::vector<Song>& songs, const std::vector<int>& chosen,
                         const ScoreOptions& options, size_t playlistSize);
