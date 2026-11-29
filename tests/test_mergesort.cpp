#include "MergeSort.h"
#include <algorithm>
#include <iostream>
#include <random>

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::cout << "FAIL line " << __LINE__ << ": " #cond "\n"; ++failures; } } while (0)

int main()
{
    CHECK(mergeSortTopK({}, 5).empty());
    CHECK(mergeSortTopK({{0.5f, 1}}, 0).empty());

    CHECK(mergeSortTopK({{0.5f, 7}}, 3).size() == 1);

    auto a = mergeSortTopK({{0.9f, 0}, {0.1f, 1}, {0.5f, 2}}, 3);
    CHECK(a[0].second == 1 && a[1].second == 2 && a[2].second == 0);

    auto b = mergeSortTopK({{0.3f, 5}, {0.3f, 2}, {0.3f, 9}, {0.1f, 4}}, 4);
    CHECK(b[0].second == 4 && b[1].second == 2 && b[2].second == 5 && b[3].second == 9);

    CHECK(mergeSortTopK({{0.2f, 0}, {0.1f, 1}}, 100).size() == 2);
    CHECK(mergeSortTopK({{0.2f, 0}, {0.1f, 1}, {0.3f, 2}}, 2).size() == 2);

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> d(0, 50);
    std::vector<SongScore> data;
    for (int i = 0; i < 100000; ++i)
        data.push_back({d(rng) / 50.0f, i});
    auto expected = data;
    std::sort(expected.begin(), expected.end());
    CHECK(mergeSortTopK(data, data.size()) == expected);

    std::cout << (failures ? "Some tests failed\n" : "All tests passed\n");
    return failures ? 1 : 0;
}
