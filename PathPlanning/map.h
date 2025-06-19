#pragma once
#ifndef MAP_H
#define MAP_H

#include <vector>
#include <string>
using namespace std;

typedef pair<int, double> Edge;
typedef vector<vector<Edge>> Graph;

Graph loadMap(const string& filename, int& startIndex, int& goalIndex);

#endif
