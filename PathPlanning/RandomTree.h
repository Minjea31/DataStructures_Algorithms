#pragma once
#include <vector>
#include <string>
#include <utility>
#include <cmath>
#include <limits>
#include <cstdlib>
#include <fstream>
#include <iostream>

using namespace std;

class RRTStar {
public:
    using Point = pair<double, double>;

    explicit RRTStar(const Point& root);

    /** Run RRT* and generate the path to the goal */
    void runRRTStar(const string& mapFile, int width, int height, const Point& goal,
        const string& outputEdgeFile, const string& pathFile);

    /** Generate path from root to goal */
    vector<pair<double, double>> buildPath(int goalId);

    /** Save path to file */
    static void savePath(const string& filename, const vector<pair<double, double>>& path);

private:
    struct Node {
        Point position;
        int parentIndex;
        double cost = 0.0;
    };

    vector<Node> nodes_;
    vector<vector<bool>> obstacleMap_;
    int width_ = 0;
    int height_ = 0;
    double stepSize_ = 5.0;
    double searchRadius_ = 10.0;

    /** Helper functions */
    int getNearestNodeIndex(const Point& point) const;
    vector<int> getNearbyNodes(const Point& point, double radius) const;
    double distance(const Point& a, const Point& b) const;
    bool isFree(double x, double y) const;
    void addNode(const Point& point, int parentIndex, double cost);
    void loadMapFromFile(const string& filename, int width, int height);
    void saveEdgesToFile(const string& filename) const;

    /** Check if a line between two points is obstacle-free */
    bool isLineObstacleFree(double x1, double y1, double x2, double y2) const;

    /** RRT* specific functions */
    int chooseBestParent(const Point& newPoint, const vector<int>& neighbors);
    void rewire(int newNodeId, const vector<int>& neighbors);
};
