#pragma once
#include <vector>
#include <utility>
#include <cstddef>

using SongScore = std::pair<float, int>;

class MaxHeap
{
public:
    MaxHeap() = default;
    explicit MaxHeap(std::size_t maxSize);

    void setMaxSize(std::size_t maxSize);
    std::size_t maxSize() const;
    std::size_t size() const;
    bool empty() const;

    const SongScore& top() const;
    void push(const SongScore& item);
    void pop();
    void clear();

    std::vector<SongScore> toSortedVector() const;

private:
    std::vector<SongScore> heap_;
    std::size_t maxSize_ = 0;

    void siftUp(std::size_t idx);
    void siftDown(std::size_t idx);
};

std::vector<SongScore> maxHeapTopK(const std::vector<SongScore>& scores, std::size_t k);