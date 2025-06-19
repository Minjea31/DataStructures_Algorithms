// RRTStar.h
#pragma once
#include <vector>
#include <string>
#include <utility>

using namespace std;

struct Node {
    int id;
    double x, y;
    int parent;
    double cost;
};

class RRTStar {
public:
    RRTStar(int width, int height);
    void loadObstacles(const string& filename);
    vector<pair<double, double>> run(int iterations);
    static void savePath(const string& filename, const vector<pair<double, double>>& path);

private:
    int width, height;
    vector<Node> nodes;
    vector<vector<bool>> obstacle;
    int startId, goalId;

    double distance(double x1, double y1, double x2, double y2);
    bool isObstacle(double x, double y);
    bool isLineObstacleFree(double x1, double y1, double x2, double y2);
    pair<double, double> randomPoint();
    int nearest(double x, double y);
    int steer(int nearestId, double x, double y, double stepSize);
    void rewire(int newNodeId, double radius);
    vector<pair<double, double>> buildPath(int goalId);
};
