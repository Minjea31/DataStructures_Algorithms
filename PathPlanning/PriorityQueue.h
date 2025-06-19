#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <vector>
#include <unordered_map>
using namespace std;

class PriorityQueue {
private:
    vector<pair<int, double>> heap;         // (정점 번호, 거리)
    unordered_map<int, int> position;       // 정점 → 힙 내 인덱스

    void heapifyUp(int i);
    void heapifyDown(int i);

public:
    void insert(int vertex, double distance);
    int extractMin();
    void decreaseKey(int vertex, double newDistance);
    bool empty() const;
    bool contains(int vertex) const;
};

#endif

