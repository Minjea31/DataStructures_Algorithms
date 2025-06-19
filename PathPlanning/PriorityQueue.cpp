#include "PriorityQueue.h"
#include <stdexcept>
#include <algorithm>
using namespace std;

void PriorityQueue::heapifyUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[i].second < heap[parent].second) {
            swap(heap[i], heap[parent]);
            position[heap[i].first] = i;
            position[heap[parent].first] = parent;
            i = parent;
        }
        else break;
    }
}

void PriorityQueue::heapifyDown(int i) {
    int left, right, smallest;
    while (true) {
        left = 2 * i + 1;
        right = 2 * i + 2;
        smallest = i;

        if (left < heap.size() && heap[left].second < heap[smallest].second)
            smallest = left;
        if (right < heap.size() && heap[right].second < heap[smallest].second)
            smallest = right;

        if (smallest != i) {
            swap(heap[i], heap[smallest]);
            position[heap[i].first] = i;
            position[heap[smallest].first] = smallest;
            i = smallest;
        }
        else break;
    }
}

void PriorityQueue::insert(int vertex, double distance) {
    heap.push_back({ vertex, distance });
    int i = heap.size() - 1;
    position[vertex] = i;
    heapifyUp(i);
}

int PriorityQueue::extractMin() {
    if (heap.empty())
        throw out_of_range("Heap is empty");

    int minVertex = heap[0].first;
    swap(heap[0], heap.back());
    heap.pop_back();
    position.erase(minVertex);

    if (!heap.empty())
        heapifyDown(0);

    return minVertex;
}

void PriorityQueue::decreaseKey(int vertex, double newDistance) {
    int i = position[vertex];
    heap[i].second = newDistance;
    heapifyUp(i);
}

bool PriorityQueue::empty() const {
    return heap.empty();
}

bool PriorityQueue::contains(int vertex) const {
    return position.count(vertex) > 0;
}
