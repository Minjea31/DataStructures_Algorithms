#include "AStar.h"
#include "PriorityQueue.h"
#include <cmath>
#include <limits>

using namespace std;

AStar::AStar(const Graph& graph, int start, int goal, int width, int height)
    : graph(graph), start(start), goal(goal), width(width), height(height),
    gCost(graph.size(), numeric_limits<double>::infinity()),
    fCost(graph.size(), numeric_limits<double>::infinity()),
    cameFrom(graph.size(), -1) {}

double AStar::heuristic(int u) {
    int ux = u % width;
    int uy = u / width;
    int gx = goal % width;
    int gy = goal / width;
    return sqrt(pow(ux - gx, 2) + pow(uy - gy, 2)); // 유클리디안 거리
}

vector<int> AStar::search() {
    PriorityQueue openSet;
    gCost[start] = 0;
    fCost[start] = heuristic(start);
    openSet.insert(start, fCost[start]);

    while (!openSet.empty()) {
        int current = openSet.extractMin();
        if (current == goal) break;

        for (const auto& edge : graph[current]) {
            int neighbor = edge.first;
            double tentativeG = gCost[current] + edge.second;

            if (tentativeG < gCost[neighbor]) {
                cameFrom[neighbor] = current;
                gCost[neighbor] = tentativeG;
                fCost[neighbor] = tentativeG + heuristic(neighbor);

                if (openSet.contains(neighbor))
                    openSet.decreaseKey(neighbor, fCost[neighbor]);
                else
                    openSet.insert(neighbor, fCost[neighbor]);
            }
        }
    }

    vector<int> path;
    for (int at = goal; at != -1; at = cameFrom[at])
        path.push_back(at);
    reverse(path.begin(), path.end());

    return path;
}
