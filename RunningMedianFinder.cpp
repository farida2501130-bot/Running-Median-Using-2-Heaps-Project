#include "RunningMedianFinder.h"
#include "InputUtils.h"
#include <fstream>
#include <stdexcept>

void RunningMedianFinder::rebalance() {
    if (maxHeap.size() > minHeap.size() + 1) {
        minHeap.push(maxHeap.top());
        maxHeap.pop();
    }
    else if (minHeap.size() > maxHeap.size() + 1) {
        maxHeap.push(minHeap.top());
        minHeap.pop();
    }
}

void RunningMedianFinder::addNumber(int number) {
    if (maxHeap.empty() || number <= maxHeap.top())
        maxHeap.push(number);
    else
        minHeap.push(number);

    rebalance();
}

bool RunningMedianFinder::isEmpty() const {
    return maxHeap.empty() && minHeap.empty();
}

int RunningMedianFinder::getTotalCount() const {
    return (int)(maxHeap.size() + minHeap.size());
}

void RunningMedianFinder::clear() {
    maxHeap.clear();
    minHeap.clear();
}

double RunningMedianFinder::getMedian() const {
    if (isEmpty())
        throw runtime_error("Cannot find the median: no numbers have been inserted.");

    if (maxHeap.size() > minHeap.size()) return maxHeap.top();
    if (minHeap.size() > maxHeap.size()) return minHeap.top();

    return (static_cast<double>(maxHeap.top()) + minHeap.top()) / 2.0;
}

vector<int> RunningMedianFinder::getMaxHeapDescending() const {
    MaxHeap copy = maxHeap;          // copy, so the real heap is not destroyed
    vector<int> result;
    while (!copy.empty()) {
        result.push_back(copy.top());
        copy.pop();
    }
    return result;
}

vector<int> RunningMedianFinder::getMinHeapAscending() const {
    MinHeap copy = minHeap;
    vector<int> result;
    while (!copy.empty()) {
        result.push_back(copy.top());
        copy.pop();
    }
    return result;
}

vector<int> RunningMedianFinder::getAllSorted() const {
    vector<int> result;

    vector<int> lower = getMaxHeapDescending();
    for (int i = (int)lower.size() - 1; i >= 0; i--)
        result.push_back(lower[i]);

    vector<int> upper = getMinHeapAscending();
    for (size_t i = 0; i < upper.size(); i++)
        result.push_back(upper[i]);

    return result;
}

bool RunningMedianFinder::saveToFile(const string& path) const {
    ofstream out(path);
    if (!out) return false;

    vector<int> all = getAllSorted();
    for (size_t i = 0; i < all.size(); i++)
        out << all[i] << "\n";

    return true;
}

bool RunningMedianFinder::loadFromFile(const string& path, int* loadedCount) {
    ifstream in(path);
    if (!in) return false;

    int count = 0;
    string line;

    while (getline(in, line)) {
        line = trim(line);
        if (isValidInteger(line)) {
            addNumber(stoi(line));
            count++;
        }
    }

    if (loadedCount) *loadedCount = count;
    return true;
}