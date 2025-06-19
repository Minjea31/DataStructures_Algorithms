#include "RandomTree.h"
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <ctime>
#include <fstream>
#include <limits>
#include <iostream>
using namespace std;

RRTStar::RRTStar(const Point& root) {
    stepSize_ = 1.5;
    searchRadius_ = 5.0; 
    nodes_.push_back({ root, -1, 0.0 });
}

void RRTStar::runRRTStar(const string& mapFile, int width, int height,
    const Point& goal, const string& outputEdgeFile, const string& pathFile) {

    width_ = width;
    height_ = height;
    loadMapFromFile(mapFile, width, height);
    srand(static_cast<unsigned int>(time(nullptr)));

    int goalId = -1;
    double goalThreshold = 1.5;
    double closestDist = numeric_limits<double>::max();
    int closestNodeId = -1;

    while (true) {
        // 샘플 포인트 생성
        double rx = 1.0 + static_cast<double>(rand()) / RAND_MAX * (width - 1);
        double ry = 1.0 + static_cast<double>(rand()) / RAND_MAX * (height - 1);
        if (!isFree(rx, ry)) continue;

        Point sample = { rx, ry };

        // 가장 가까운 노드 탐색
        int nearest = getNearestNodeIndex(sample);
        Point nearestPt = nodes_[nearest].position;

        // 확장 방향 계산
        double dx = rx - nearestPt.first;
        double dy = ry - nearestPt.second;
        double dist = sqrt(dx * dx + dy * dy);

        // dist가 stepSize_보다 작으면 무시 (stepSize_만큼만 확장)
        if (dist < stepSize_) continue;

        // stepSize_만큼만 확장
        rx = nearestPt.first + stepSize_ * dx / dist;
        ry = nearestPt.second + stepSize_ * dy / dist;
        sample = { rx, ry };

        if (!isLineObstacleFree(nearestPt.first, nearestPt.second, sample.first, sample.second))
            continue;

        // 주변 노드 탐색 (searchRadius_ 내 모든 노드 중 거리 2.0 이하로 후보 제한)
        vector<int> neighborsAll = getNearbyNodes(sample, searchRadius_);
        vector<int> neighbors;
        for (int idx : neighborsAll) {
            double d = distance(nodes_[idx].position, sample);
            if (d <= 2.0) {  // 부모 후보군 제한: 2.0 이하인 노드만
                neighbors.push_back(idx);
            }
        }

        int bestParent = chooseBestParent(sample, neighbors);
        if (bestParent == -1) continue;

        double newCost = nodes_[bestParent].cost + distance(nodes_[bestParent].position, sample);
        nodes_.push_back({ sample, bestParent, newCost });
        int newNodeId = static_cast<int>(nodes_.size()) - 1;

        // 주변 노드들을 재결선 (부모 변경 시 반드시 장애물 충돌 검사 포함)
        rewire(newNodeId, neighbors);

        // 목표 지점에 도달했는지 확인
        double distToGoal = distance(sample, goal);
        if (distToGoal < goalThreshold) {
            if (isLineObstacleFree(sample.first, sample.second, goal.first, goal.second)) {
                double finalCost = nodes_[newNodeId].cost + distance(sample, goal);
                nodes_.push_back({ goal, newNodeId, finalCost });
                goalId = static_cast<int>(nodes_.size()) - 1;
                break;
            }
        }

        if (distToGoal < closestDist) {
            closestDist = distToGoal;
            closestNodeId = newNodeId;
        }
    }

    if (goalId != -1) {
        auto path = buildPath(goalId);
        savePath(pathFile, path);
    }
    else if (closestNodeId != -1) {
        auto path = buildPath(closestNodeId);
        savePath(pathFile, path);
    }

    saveEdgesToFile(outputEdgeFile);
}

int RRTStar::getNearestNodeIndex(const Point& point) const {
    int nearestIndex = -1;
    double minDist = numeric_limits<double>::max();
    for (int i = 0; i < (int)nodes_.size(); ++i) {
        double d = distance(point, nodes_[i].position);
        if (d < minDist) {
            minDist = d;
            nearestIndex = i;
        }
    }
    return nearestIndex;
}

vector<int> RRTStar::getNearbyNodes(const Point& point, double radius) const {
    vector<int> result;
    for (int i = 0; i < (int)nodes_.size(); ++i) {
        if (distance(nodes_[i].position, point) <= radius)
            result.push_back(i);
    }
    return result;
}

int RRTStar::chooseBestParent(const Point& newPoint, const vector<int>& neighbors) {
    int bestParent = -1;
    double minCost = numeric_limits<double>::max();

    for (int idx : neighbors) {
        if (!isLineObstacleFree(nodes_[idx].position.first, nodes_[idx].position.second,
            newPoint.first, newPoint.second)) continue;

        double newCost = nodes_[idx].cost + distance(nodes_[idx].position, newPoint);
        if (newCost < minCost) {
            minCost = newCost;
            bestParent = idx;
        }
    }
    return bestParent;
}

void RRTStar::rewire(int newNodeId, const vector<int>& neighbors) {
    const Point& newPos = nodes_[newNodeId].position;

    for (int idx : neighbors) {
        const Point& neighborPos = nodes_[idx].position;

        if (!isLineObstacleFree(newPos.first, newPos.second, neighborPos.first, neighborPos.second))
            continue;

        double newCost = nodes_[newNodeId].cost + distance(newPos, neighborPos);

        if (newCost < nodes_[idx].cost) {
            nodes_[idx].parentIndex = newNodeId;
            nodes_[idx].cost = newCost;
        }
    }
}

void RRTStar::addNode(const Point& point, int parentIndex, double cost) {
    nodes_.push_back({ point, parentIndex, cost });
}

double RRTStar::distance(const Point& a, const Point& b) const {
    double dx = a.first - b.first;
    double dy = a.second - b.second;
    return sqrt(dx * dx + dy * dy);
}

bool RRTStar::isFree(double x, double y) const {
    int xi = static_cast<int>(x);
    int yi = static_cast<int>(y);
    return xi >= 0 && xi < width_ && yi >= 0 && yi < height_ && !obstacleMap_[yi][xi];
}

bool RRTStar::isLineObstacleFree(double x1, double y1, double x2, double y2) const {
    int steps = 200; // 샘플링 횟수 증가
    double buffer = 0.2; // 버퍼 확대
    double bufferStep = 0.05; // 버퍼 내부 더 촘촘한 검사

    for (int i = 0; i <= steps; ++i) {
        double t = static_cast<double>(i) / steps;
        double x = x1 + t * (x2 - x1);
        double y = y1 + t * (y2 - y1);

        for (double dx = -buffer; dx <= buffer; dx += bufferStep) {
            for (double dy = -buffer; dy <= buffer; dy += bufferStep) {
                int xi = static_cast<int>(round(x + dx));
                int yi = static_cast<int>(round(y + dy));
                if (xi >= 0 && xi < width_ && yi >= 0 && yi < height_ && obstacleMap_[yi][xi]) {
                    return false;
                }
            }
        }
    }
    return true;
}

void RRTStar::loadMapFromFile(const string& filename, int width, int height) {
    obstacleMap_.clear();
    obstacleMap_.resize(height, vector<bool>(width, false));
    ifstream fin(filename);
    if (!fin) throw runtime_error("Cannot open map file: " + filename);

    int numObs;
    fin >> numObs;
    for (int i = 0; i < numObs; ++i) {
        int l, t, r, b;
        fin >> l >> t >> r >> b;
        r--; b--;
        for (int y = t; y <= b; ++y)
            for (int x = l; x <= r; ++x)
                if (x >= 0 && x < width && y >= 0 && y < height)
                    obstacleMap_[y][x] = true;
    }
}

void RRTStar::saveEdgesToFile(const string& filename) const {
    ofstream fout(filename);
    if (!fout) throw runtime_error("Failed to open file: " + filename);

    for (const auto& node : nodes_) {
        if (node.parentIndex != -1) {
            const auto& p = nodes_[node.parentIndex].position;
            fout << p.first << " " << p.second << " "
                << node.position.first << " " << node.position.second << "\n";
        }
    }
}

vector<pair<double, double>> RRTStar::buildPath(int goalId) {
    vector<pair<double, double>> path;
    for (int id = goalId; id != -1; id = nodes_[id].parentIndex)
        path.push_back(nodes_[id].position);
    reverse(path.begin(), path.end());
    return path;
}

void RRTStar::savePath(const string& filename, const vector<pair<double, double>>& path) {
    ofstream fout(filename);
    for (const auto& p : path)
        fout << p.first << " " << p.second << endl;
    fout.close();
}
