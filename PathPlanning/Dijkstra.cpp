#include "Dijkstra.h"
#include "PriorityQueue.h"
#include <limits>
#include <algorithm>

using namespace std;

// 다익스트라 알고리즘: 시작점으로부터 모든 노드까지의 최단 거리 계산
vector<double> dijkstra(const Graph& graph, int start, vector<int>& previous) {
    int V = graph.size();
    vector<double> distance(V, numeric_limits<double>::infinity());
    previous.assign(V, -1);

    PriorityQueue pq;
    distance[start] = 0.0;
    pq.insert(start, 0.0);

    while (!pq.empty()) {
        int u = pq.extractMin();

        for (const auto& edge : graph[u]) {
            int v = edge.first;
            double weight = edge.second;

            double alt = distance[u] + weight;
            if (alt < distance[v]) {
                distance[v] = alt;
                previous[v] = u;

                if (pq.contains(v))
                    pq.decreaseKey(v, alt);
                else
                    pq.insert(v, alt);
            }
        }
    }

    return distance;
}

// 목표 노드까지의 최단 경로를 복원하는 함수
vector<int> reconstructPath(int goal, const vector<int>& previous) {
    vector<int> path;
    for (int v = goal; v != -1; v = previous[v])
        path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}
