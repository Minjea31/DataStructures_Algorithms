#include "map.h"
#include <iostream>
#include <fstream>
#include <cmath>
#include <limits>
using namespace std;

const int WIDTH = 20;
const int HEIGHT = 20;
const int dx[8] = { 0, 1, 0, -1, -1, 1, 1, -1 };
const int dy[8] = { -1, 0, 1, 0, -1, -1, 1, 1 };
const double cost[8] = { 1, 1, 1, 1, 1.4, 1.4, 1.4, 1.4 };

// (x, y) → 1D index
int toIndex(int x, int y) {
    return (y - 1) * WIDTH + (x - 1);
}

Graph loadMap(const string& filename, int& startIndex, int& goalIndex) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "파일 열기 실패: " << filename << endl;
        exit(1);
    }

    vector<vector<bool>> obstacle(HEIGHT + 1, vector<bool>(WIDTH + 1, false));
    int numObs;
    fin >> numObs;

    for (int i = 0; i < numObs; ++i) {
        int l, t, r, b;
        fin >> l >> t >> r >> b;
        for (int y = t; y <= b; ++y) {
            for (int x = l; x <= r; ++x) {
                if (x >= 1 && x <= WIDTH && y >= 1 && y <= HEIGHT)
                    obstacle[y][x] = true;
            }
        }
    }

    fin.close();

    Graph graph(WIDTH * HEIGHT);
    for (int y = 1; y <= HEIGHT; ++y) {
        for (int x = 1; x <= WIDTH; ++x) {
            if (obstacle[y][x]) continue;
            int u = toIndex(x, y);
            for (int dir = 0; dir < 8; ++dir) {
                int nx = x + dx[dir];
                int ny = y + dy[dir];
                if (nx >= 1 && nx <= WIDTH && ny >= 1 && ny <= HEIGHT && !obstacle[ny][nx]) {
                    int v = toIndex(nx, ny);
                    graph[u].push_back({ v, cost[dir] });
                }
            }
        }
    }

    startIndex = toIndex(1, 1);
    goalIndex = toIndex(WIDTH, HEIGHT);
    return graph;
}
