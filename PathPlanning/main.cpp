#include <iostream>
#include <fstream>
#include <string>
#include <locale>
#include <sstream>
#include <chrono>  // 시간을 측정하기 위한 헤더
#include <cmath>
#include "map.h"
#include "PriorityQueue.h"
#include "AStar.h"
#include "Dijkstra.h"
#include "RandomTree.h"

using namespace std;
using namespace std::chrono;  // 시간을 측정하기 위한 네임스페이스

// 경로를 파일에 저장하는 함수
void savePath(const vector<int>& path, const string& filename) {
    ofstream fout(filename);
    for (int idx : path) {
        int x = idx % 20 + 1;  // 1-based index로 변환
        int y = idx / 20 + 1;
        fout << x << " " << y << endl;
    }
    fout.close();
}

// 장애물에 "20"이 포함되어 있는지 확인하는 함수
bool isInvalidMap(const string& filename) {
    ifstream fin(filename);
    if (!fin) {
        cerr << "파일을 열 수 없습니다: " << filename << endl;
        return true;
    }

    int numObs;
    fin >> numObs;
    for (int i = 0; i < numObs; ++i) {
        int l, t, r, b;
        fin >> l >> t >> r >> b;

        // 20이 포함된 장애물이 있으면 잘못된 맵으로 간주
        if (l <= 20 && r >= 20 && t <= 20 && b >= 20) {
            return true;
        }
    }
    return false;
}

// 맵 파일 형식이 올바른지 검사하는 함수
bool isMapFormatCorrect(const string& filename) {
    ifstream fin(filename);
    if (!fin) {
        cerr << "파일을 열 수 없습니다: " << filename << endl;
        return false;
    }

    string line;
    while (getline(fin, line)) {
        // 숫자와 공백만 있는지 확인
        for (char c : line) {
            if (!isdigit(c) && !isspace(c)) {
                cerr << "맵 형식이 잘못되었습니다: 숫자와 공백만 있어야 합니다." << endl;
                return false;
            }
        }
    }
    return true;
}

// 경로 길이를 계산하는 함수 (대각선 = 1.4, 직선 = 1.0)
double calculatePathLength(const vector<int>& path) {
    double length = 0.0;
    for (size_t i = 1; i < path.size(); ++i) {
        int x1 = (path[i - 1] % 20) + 1;
        int y1 = (path[i - 1] / 20) + 1;
        int x2 = (path[i] % 20) + 1;
        int y2 = (path[i] / 20) + 1;

        int dx = abs(x2 - x1);
        int dy = abs(y2 - y1);

        if (dx == 1 && dy == 1) {
            length += 1.4;  // 대각선
        }
        else if ((dx == 1 && dy == 0) || (dx == 0 && dy == 1)) {
            length += 1.0;  // 직선
        }
        else {
            // 비정상적인 경우: 유클리드 거리 사용
            length += sqrt(dx * dx + dy * dy);
        }
    }
    return length;
}

int main() {
    int start, goal;
    int startX = 0, startY = 0;
    int goalX = 20, goalY = 20;

    // 맵 파일 형식 검사
    if (!isMapFormatCorrect("map.txt")) {
        return 0;  // 프로그램 종료
    }

    // 맵 파일 검사
    if (isInvalidMap("map.txt")) {
        cout << "잘못된 맵입니다." << endl;
        return 0;  // 프로그램 종료
    }

    // 지도 로드
    Graph graph = loadMap("map.txt", start, goal); // map.txt에서 그래프 로드, start와 goal 설정

    while (true) {
        // 알고리즘 선택
        cout << "어떤 알고리즘을 선택하시겠습니까?" << endl;
        cout << "1. Dijkstra" << endl;
        cout << "2. A* (AStar)" << endl;
        cout << "3. Random Tree (RRT)" << endl;
        cout << "0. 종료" << endl;
        cout << "선 택 : ";

        int choice;
        cin >> choice;
        cout << endl;
        if (choice == 0) {
            cout << "프로그램을 종료합니다." << endl;
            break;
        }

        auto startTime = high_resolution_clock::now();  // 알고리즘 시작 시간

        switch (choice) {
        case 1:
            // 다익스트라 알고리즘 실행
        {
            vector<int> previous;
            vector<double> dist = dijkstra(graph, start, previous);
            vector<int> pathD = reconstructPath(goal, previous);
            savePath(pathD, "path_D.txt");
            cout << "다익스트라 경로를 path_D.txt에 저장했습니다." << endl;
            cout << "=================================\n경로 길이: " << calculatePathLength(pathD) << endl;
        }
        break;

        case 2:
            // A* 알고리즘 실행
        {
            AStar astar(graph, start, goal, 20, 20);
            vector<int> pathA = astar.search();
            savePath(pathA, "path_A.txt");
            cout << "A* 경로를 path_A.txt에 저장했습니다." << endl;
            cout << "=================================\n경로 길이: " << calculatePathLength(pathA) << endl;
        }
        break;

        case 3:
            // 랜덤 트리 알고리즘 실행
        {
            RRTStar tree({ 1.0, 1.0 });
            tree.runRRTStar("map.txt", 20, 20, { 20.0, 20.0 }, "Path_T.txt", "Path_R.txt");

            // RRT* 경로 읽어오기
            ifstream fin("Path_R.txt");
            vector<int> pathR;
            string line;
            while (getline(fin, line)) {
                istringstream iss(line);
                double x_d, y_d;
                if (!(iss >> x_d >> y_d)) break;
                int x = static_cast<int>(round(x_d));
                int y = static_cast<int>(round(y_d));
                int idx = (y - 1) * 20 + (x - 1);
                pathR.push_back(idx);
            }
            fin.close();

            cout << "RRT* 경로를 Path_T.txt와 Path_R.txt에 저장했습니다." << endl;
            cout << "경로 길이: " << calculatePathLength(pathR) << endl;
        }
        break;

        default:
            cout << "잘못된 입력입니다. 다시 시도하세요.\n============================================" << endl;
            continue;
        }

        auto endTime = high_resolution_clock::now();  // 알고리즘 종료 시간
        auto duration = duration_cast<milliseconds>(endTime - startTime);  // 시간 차 계산

        cout << "알고리즘 수행 시간: " << duration.count() << " 밀리초" << endl;
        cout << "=================================\n\n";
    }

    return 0;
}
