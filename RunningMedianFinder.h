#pragma once

#include <vector>
#include <string>
#include "Heap.h"

using namespace std;

class RunningMedianFinder {
    MaxHeap maxHeap;   // lower half of the numbers
    MinHeap minHeap;   // upper half of the numbers

    void rebalance();

public:
    void addNumber(int number);
    double getMedian() const;
    bool isEmpty() const;
    int getTotalCount() const;
    void clear();

    size_t maxHeapSize() const { return maxHeap.size(); }
    size_t minHeapSize() const { return minHeap.size(); }
    bool maxHeapEmpty() const { return maxHeap.empty(); }
    bool minHeapEmpty() const { return minHeap.empty(); }
    int maxHeapTop() const { return maxHeap.top(); }
    int minHeapTop() const { return minHeap.top(); }

    vector<int> getMaxHeapDescending() const;
    vector<int> getMinHeapAscending() const;
    vector<int> getAllSorted() const;

    bool saveToFile(const string& path) const;
    bool loadFromFile(const string& path, int* loadedCount = nullptr);
};
