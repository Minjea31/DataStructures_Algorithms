#pragma once
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;

typedef pair<int, double> Edge;
typedef vector<vector<Edge>> Graph;

class AStar {
public:
    AStar(const Graph& graph, int start, int goal, int width, int height);
    vector<int> search(); // 경로를 찾아서 반환

private:
    const Graph& graph;
    int start, goal;
    int width, height;
    vector<double> gCost;    // 시작점으로부터의 실제 거리
    vector<double> fCost;    // f = g + h (추정 총 비용)
    vector<int> cameFrom;    // 경로 추적
    double heuristic(int u); // 휴리스틱 함수
};

