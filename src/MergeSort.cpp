#include "MergeSort.h"

// lower score goes first, if tied the lower index goes first
static bool lessThan(const SongScore& a, const SongScore& b)
{
    if (a.first != b.first)
        return a.first < b.first;
    return a.second < b.second;
}

static void merge(std::vector<SongScore>& v, std::vector<SongScore>& tmp,
                  std::size_t lo, std::size_t mid, std::size_t hi)
{
    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi)
        tmp[k++] = lessThan(v[j], v[i]) ? v[j++] : v[i++];
    while (i < mid) tmp[k++] = v[i++];
    while (j < hi)  tmp[k++] = v[j++];
    for (std::size_t x = lo; x < hi; ++x)
        v[x] = tmp[x];
}

static void mergeSortHelper(std::vector<SongScore>& v, std::vector<SongScore>& tmp,
                            std::size_t lo, std::size_t hi)
{
    if (hi - lo < 2)
        return;
    std::size_t mid = lo + (hi - lo) / 2;
    mergeSortHelper(v, tmp, lo, mid);
    mergeSortHelper(v, tmp, mid, hi);
    merge(v, tmp, lo, mid, hi);
}

void mergeSort(std::vector<SongScore>& v)
{
    std::vector<SongScore> tmp(v.size());
    mergeSortHelper(v, tmp, 0, v.size());
}

std::vector<SongScore> mergeSortTopK(std::vector<SongScore> scores, std::size_t k)
{
    mergeSort(scores);
    if (k < scores.size())
        scores.resize(k);
    return scores;
}
