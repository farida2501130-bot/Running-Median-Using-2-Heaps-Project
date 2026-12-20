#pragma once

#include <vector>
#include <utility>
#include <stdexcept>

using namespace std;

class Heap {
    vector<int> data;
    bool isMaxHeap;

    bool higher(int a, int b) const { return isMaxHeap ? a > b : a < b; }

    void heapifyUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (!higher(data[i], data[p])) break;
            swap(data[i], data[p]);
            i = p;
        }
    }

    void heapifyDown(int i) {
        int n = (int)data.size();
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, best = i;
            if (l < n && higher(data[l], data[best])) best = l;
            if (r < n && higher(data[r], data[best])) best = r;
            if (best == i) break;
            swap(data[i], data[best]);
            i = best;
        }
    }

public:
    Heap(bool maxHeapType) : isMaxHeap(maxHeapType) {}

    void push(int v) { data.push_back(v); heapifyUp((int)data.size() - 1); }

    int top() const {
        if (data.empty()) throw runtime_error("Heap is empty");
        return data.front();
    }

    void pop() {
        if (data.empty()) throw runtime_error("Heap is empty");
        data[0] = data.back();
        data.pop_back();
        if (!data.empty()) heapifyDown(0);
    }

    size_t size() const { return data.size(); }
    bool empty() const { return data.empty(); }
    void clear() { data.clear(); }
};

class MaxHeap : public Heap { public: MaxHeap() : Heap(true) {} };
class MinHeap : public Heap { public: MinHeap() : Heap(false) {} };