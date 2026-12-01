#include "MaxHeap.h"
#include <iostream>

int main()
{
    auto result = maxHeapTopK(
        {{0.9f, 0}, {0.1f, 1}, {0.5f, 2}, {0.2f, 3}},
        2
    );

    if (result.size() != 2 ||
        result[0] != SongScore{0.1f, 1} ||
        result[1] != SongScore{0.2f, 3})
    {
        std::cerr << "Max heap test failed\n";
        return 1;
    }

    std::cout << "Max heap test passed\n";
    return 0;
}
