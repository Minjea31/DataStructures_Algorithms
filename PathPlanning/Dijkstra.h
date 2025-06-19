#pragma once
#include <vector>
using namespace std;

typedef pair<int, double> Edge;
typedef vector<vector<Edge>> Graph;

vector<double> dijkstra(const Graph& graph, int start, vector<int>& previous);
vector<int> reconstructPath(int goal, const vector<int>& previous);

