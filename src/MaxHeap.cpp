#include "MaxHeap.h"
#include <algorithm>

static bool higherMaxHeapPriority(const SongScore& a, const SongScore& b)
{
    if (a.first != b.first)
        return a.first > b.first;
    return a.second > b.second;
}

MaxHeap::MaxHeap(std::size_t maxSize) 
    : maxSize_(maxSize)
{
    if (maxSize_ > 0)
        heap_.reserve(maxSize_);
}

void MaxHeap::setMaxSize(std::size_t maxSize)
{
    maxSize_ = maxSize;
    if (maxSize_ > 0 && heap_.capacity() < maxSize_)
        heap_.reserve(maxSize_);
    while (heap_.size() > maxSize_)
        pop();
}

std::size_t MaxHeap::maxSize() const
{
    return maxSize_;
}

std::size_t MaxHeap::size() const
{
    return heap_.size();
}

bool MaxHeap::empty() const
{
    return heap_.empty();
}

const SongScore& MaxHeap::top() const
{
    return heap_.front();
}

void MaxHeap::siftUp(std::size_t idx)
{
    while (idx > 0)
    {
        std::size_t parent = (idx - 1) / 2;
        if (higherMaxHeapPriority(heap_[idx], heap_[parent]))
        {
            std::swap(heap_[idx], heap_[parent]);
            idx = parent;
        }
        else
        {
            break;
        }
    }
}

void MaxHeap::siftDown(std::size_t idx)
{
    std::size_t n = heap_.size();
    while (true)
    {
        std::size_t left = 2 * idx + 1;
        std::size_t right = 2 * idx + 2;
        std::size_t largest = idx;

        if (left < n && higherMaxHeapPriority(heap_[left], heap_[largest]))
            largest = left;
        if (right < n && higherMaxHeapPriority(heap_[right], heap_[largest]))
            largest = right;

        if (largest != idx)
        {
            std::swap(heap_[idx], heap_[largest]);
            idx = largest;
        }
        else
        {
            break;
        }
    }
}

void MaxHeap::push(const SongScore& item)
{
    if (maxSize_ == 0)
        return;

    if (heap_.size() < maxSize_)
    {
        heap_.push_back(item);
        siftUp(heap_.size() - 1);
    }
    else if (higherMaxHeapPriority(heap_.front(), item))
    {
        heap_[0] = item;
        siftDown(0);
    }
}

void MaxHeap::pop()
{
    if (heap_.empty())
        return;

    heap_[0] = heap_.back();
    heap_.pop_back();
    if (!heap_.empty())
        siftDown(0);
}

void MaxHeap::clear()
{
    heap_.clear();
}

std::vector<SongScore> MaxHeap::toSortedVector() const
{
    std::vector<SongScore> out = heap_;
    std::sort(out.begin(), out.end(), [](const SongScore& a, const SongScore& b) {
        if (a.first != b.first)
            return a.first < b.first;
        return a.second < b.second;
    });
    return out;
}

std::vector<SongScore> maxHeapTopK(const std::vector<SongScore>& scores, std::size_t k)
{
    if (k == 0 || scores.empty())
        return {};

    MaxHeap heap(k);
    for (const SongScore& s : scores)
        heap.push(s);

    return heap.toSortedVector();
}