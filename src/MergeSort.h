#pragma once
#include <vector>
#include <utility>
#include <cstddef>

// score and song index, lower score means more similar
using SongScore = std::pair<float, int>;

void mergeSort(std::vector<SongScore>& v);

std::vector<SongScore> mergeSortTopK(std::vector<SongScore> scores, std::size_t k);
