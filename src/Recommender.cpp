#include "Recommender.h"
#include <chrono>
#include "MaxHeap.h"
#include "MergeSort.h"

using Clock = std::chrono::steady_clock;

static double ms(Clock::time_point a, Clock::time_point b)
{
    return std::chrono::duration<double, std::milli>(b - a).count();
}

Recommendation recommend(const std::vector<Song>& songs, const std::vector<int>& chosen,
                         const ScoreOptions& options, size_t playlistSize)
{
    Recommendation result;

    std::vector<SongScore> scores = scoreSongs(songs, chosen, options);
    if (scores.empty())
        return result;

    auto t0 = Clock::now();
    std::vector<SongScore> byMergeSort = mergeSortTopK(scores, playlistSize);
    auto t1 = Clock::now();
    std::vector<SongScore> byHeap = maxHeapTopK(scores, playlistSize);
    auto t2 = Clock::now();

    result.mergeSortMs = ms(t0, t1);
    result.heapMs = ms(t1, t2);
    result.methodsMatch = (byMergeSort == byHeap);

    for (const SongScore& s : byMergeSort)
        result.songs.push_back(s.second);
    return result;
}
