// RRTStar.cpp
#include "RRTStar.h"
#include <cmath>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <algorithm>

RRTStar::RRTStar(int width, int height)
    : width(width), height(height) {
    obstacle.resize(height + 1, vector<bool>(width + 1, false));
    srand(static_cast<unsigned int>(time(nullptr)));

    Node start = { 0, 1.0, 1.0, -1, 0.0 };
    nodes.push_back(start);
    startId = 0;
    goalId = -1;
}

void RRTStar::loadObstacles(const string& filename) {
    ifstream fin(filename);
    int numObs;
    fin >> numObs;

    for (int i = 0; i < numObs; ++i) {
        int l, t, r, b;
        fin >> l >> t >> r >> b;
        for (int y = t; y <= b; ++y)
            for (int x = l; x <= r; ++x)
                if (x >= 1 && x <= width && y >= 1 && y <= height)
                    obstacle[y][x] = true;
    }
    fin.close();
}

bool RRTStar::isObstacle(double x, double y) {
    int ix = static_cast<int>(round(x)), iy = static_cast<int>(round(y));
    return ix < 1 || ix > width || iy < 1 || iy > height || obstacle[iy][ix];
}

bool RRTStar::isLineObstacleFree(double x1, double y1, double x2, double y2) {
    int steps = 20;
    for (int i = 0; i <= steps; ++i) {
        double t = static_cast<double>(i) / steps;
        double x = x1 + t * (x2 - x1);
        double y = y1 + t * (y2 - y1);
        if (isObstacle(x, y)) return false;
    }
    return true;
}

double RRTStar::distance(double x1, double y1, double x2, double y2) {
    return hypot(x1 - x2, y1 - y2);
}

pair<double, double> RRTStar::randomPoint() {
    return make_pair(1 + rand() % width, 1 + rand() % height);
}

int RRTStar::nearest(double x, double y) {
    double minDist = numeric_limits<double>::max();
    int nearestId = -1;
    for (int i = 0; i < nodes.size(); ++i) {
        double d = distance(nodes[i].x, nodes[i].y, x, y);
        if (d < minDist) {
            minDist = d;
            nearestId = i;
        }
    }
    return nearestId;
}

int RRTStar::steer(int nearestId, double x, double y, double stepSize) {
    Node from = nodes[nearestId];
    double theta = atan2(y - from.y, x - from.x);
    double newX = from.x + stepSize * cos(theta);
    double newY = from.y + stepSize * sin(theta);

    if (isObstacle(newX, newY)) return -1;
    if (!isLineObstacleFree(from.x, from.y, newX, newY)) return -1;

    Node newNode;
    newNode.id = nodes.size();
    newNode.x = newX;
    newNode.y = newY;
    newNode.parent = nearestId;
    newNode.cost = from.cost + distance(from.x, from.y, newX, newY);
    nodes.push_back(newNode);
    return newNode.id;
}

void RRTStar::rewire(int newNodeId, double radius) {
    Node& newNode = nodes[newNodeId];
    for (Node& other : nodes) {
        if (other.id == newNode.id) continue;
        if (distance(newNode.x, newNode.y, other.x, other.y) < radius &&
            newNode.cost + distance(newNode.x, newNode.y, other.x, other.y) < other.cost &&
            isLineObstacleFree(newNode.x, newNode.y, other.x, other.y)) {
            other.parent = newNode.id;
            other.cost = newNode.cost + distance(newNode.x, newNode.y, other.x, other.y);
        }
    }
}

vector<pair<double, double>> RRTStar::buildPath(int goalId) {
    vector<pair<double, double>> path;
    for (int id = goalId; id != -1; id = nodes[id].parent) {
        path.push_back(make_pair(nodes[id].x, nodes[id].y));
    }
    reverse(path.begin(), path.end());
    return path;
}

vector<pair<double, double>> RRTStar::run(int iterations) {
    double goalX = 20.0, goalY = 20.0;
    double stepSize = 1.0;
    double rewireRadius = 3.0;

    for (int i = 0; i < iterations; ++i) {
        pair<double, double> pt = randomPoint();
        double rx = pt.first, ry = pt.second;

        int nearId = nearest(rx, ry);
        int newId = steer(nearId, rx, ry, stepSize);

        if (newId != -1)
            rewire(newId, rewireRadius);

        if (distance(nodes.back().x, nodes.back().y, goalX, goalY) < 1.5 &&
            isLineObstacleFree(nodes.back().x, nodes.back().y, goalX, goalY)) {
            Node goalNode = { static_cast<int>(nodes.size()), goalX, goalY, nodes.back().id,
                              nodes.back().cost + distance(nodes.back().x, nodes.back().y, goalX, goalY) };
            nodes.push_back(goalNode);
            goalId = goalNode.id;
            break;
        }
    }

    return (goalId != -1) ? buildPath(goalId) : vector<pair<double, double>>();
}

void RRTStar::savePath(const string& filename, const vector<pair<double, double>>& path) {
    ofstream fout(filename);
    for (auto& p : path) {
        fout << p.first << " " << p.second << endl;
    }
    fout.close();
}
