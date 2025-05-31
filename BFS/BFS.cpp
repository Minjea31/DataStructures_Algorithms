#include "BFS.h"

//생성자
BFS::BFS(AdjacencyList& graph)
    : graph(graph)
{
    int n = graph.size();
    color.assign(n + 1, WHITE); //모두 White 로 초기화
    dist.assign(n + 1, INT_MAX);  //거리 모두 무한대로 초기화
    parent.assign(n + 1, -1); //부모 정점도 NULL로 초기화
}

void BFS::BFS_run(int source)
{
    int n = graph.size();
    color.assign(n + 1, WHITE);
    dist.assign(n + 1, INT_MAX);
    parent.assign(n + 1, -1);

    Queue Q(n + 1);
    color[source] = GRAY; //처음 발견된 정점(시작점)을 gray로 수정
    dist[source] = 0; // 거리 0으로 설정
    Q.enqueue(source); //Queue에 저장

    //Queue가 빌때까지 계속 반복
    while (!Q.empty())
    {
        //Queue에 있는 정점을 꺼냄
        int u = Q.dequeue();
        vector<int>& neighbors = graph.getNeighbors(u);
        for (size_t i = 0; i < neighbors.size(); ++i)
        {
            int v = neighbors[i];
            if (color[v] == WHITE) {
                color[v] = GRAY;
                dist[v] = dist[u] + 1;
                parent[v] = u;
                Q.enqueue(v);
            }
        }
        color[u] = BLACK;
    }
}

//경로 출력
void BFS::printPath(int source, int v)
{
    if (parent[v] == -1)
    {
        cout << source << " 에서 " << v << " 까지 Path가 존재하지 않습니다.";
        return;
    }

    // 역추적해서 경로 노드들을 모은다.
    vector<int> path;
    for (int cur = v; cur != -1; cur = parent[cur])
    {
        path.push_back(cur);
        if (cur == source) break;
    }

    // 뒤집어서 source→…→v 순서로 만든다.
    reverse(path.begin(), path.end());

    // 화살표(->) 구분자와 함께 출력
    for (size_t i = 0; i < path.size(); ++i)
    {
        if (i) cout << " -> ";
        cout << path[i];
    }
}

//거리 반환
int BFS::getDistance(int v)
{
    return dist[v];
}
