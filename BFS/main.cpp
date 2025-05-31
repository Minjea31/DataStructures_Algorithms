#include "Adjacency_List.h"
#include "BFS.h"
#include "Queue.h"

#include <climits> 
using namespace std;

int main()
{
    //graph1 파일 열기
    FILE* fp = nullptr;
    if (freopen_s(&fp, "graph1.txt", "r", stdin) != 0)
    {
        cout << "graph1.txt 열기 실패\n";
        return 1;
    }

    //n에 vertex수 저장
    int n;
    cin >> n;
    AdjacencyList graph(n);


    // 순회하면서 값이 1인 경우에만 addEdge 호출
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; ++j)
        {
            int v;
            cin >> v;
            if (v == 1)
            {
                graph.addEdge(i, j);
            }
        }
    }

    int s = 1; //시작점을 1로 설정
    BFS bfs(graph);
    bfs.BFS_run(s);

    //시작점을 제외한 정점까지의 경로와 거리를 출력
    for (int v = 2; v <= n; ++v)
    {
        bfs.printPath(s, v);
        int d = bfs.getDistance(v);
        if (d < INT_MAX)
        {
            cout << " : " << d;
        }
        cout << '\n';
    }

    return 0;
}
