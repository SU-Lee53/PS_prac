/*
이분 그래프 https://acmicpc.net/problem/1707
시간 제한	메모리 제한	제출	정답	맞힌 사람	정답 비율
2 초	256 MB	119975	35042	22251	26.468%
문제
그래프의 정점의 집합을 둘로 분할하여, 각 집합에 속한 정점끼리는 서로 인접하지 않도록 분할할 수 있을 때,
그러한 그래프를 특별히 이분 그래프 (Bipartite Graph) 라 부른다.

그래프가 입력으로 주어졌을 때, 이 그래프가 이분 그래프인지 아닌지 판별하는 프로그램을 작성하시오.

입력
입력은 여러 개의 테스트 케이스로 구성되어 있는데, 첫째 줄에 테스트 케이스의 개수 K가 주어진다.
각 테스트 케이스의 첫째 줄에는 그래프의 정점의 개수 V와 간선의 개수 E가 빈 칸을 사이에 두고 순서대로 주어진다.
각 정점에는 1부터 V까지 차례로 번호가 붙어 있다.
이어서 둘째 줄부터 E개의 줄에 걸쳐 간선에 대한 정보가 주어지는데, 각 줄에 인접한 두 정점의 번호 u, v (u ≠ v)가 빈 칸을 사이에 두고 주어진다.

출력
K개의 줄에 걸쳐 입력으로 주어진 그래프가 이분 그래프이면 YES, 아니면 NO를 순서대로 출력한다.

제한
2 ≤ K ≤ 5
1 ≤ V ≤ 20,000
1 ≤ E ≤ 200,000
예제 입력 1
2
3 2
1 3
2 3
4 4
1 2
2 3
3 4
4 2
예제 출력 1
YES
NO

*/

#include <iostream>
#include <vector>

using namespace std;

int main()
{
    int K; cin >> K;
    for (int i = 0; i < K; ++i) {
        int V, E; cin >> V >> E;
        vector<vector<int>> edges(V+1, vector<int>{});
        for (int j = 0; j < E; ++j) {
            int u, v; cin >> u >> v;
            edges[u].push_back(v);
            edges[v].push_back(u);
        }

        vector<bool> visited(V+1, false);
        auto fnSolver = [&](int startV) -> bool {
            vector<vector<bool>> groups(2, vector<bool>(V+1, false));
            groups[0][startV] = true;

            vector<int> s;
            s.push_back(startV);
            while (!s.empty()) {
                int curV = s.back();
                s.pop_back();
                visited[curV] = true;

                int curG = (groups[0][curV] == true) ? 0 : 1;
                int nextG = (curG + 1) % 2;
                for (int nextV : edges[curV]) {
                    if (groups[0][nextV] == false && groups[1][nextV] == false) {   // 다음 정점의 집합이 결정되지 않은 경우
                        s.push_back(nextV);
                        groups[nextG][nextV] = true;
                    }
                    else if (groups[curG][nextV] == true) { // 다음 정점이 현재 집합과 같은 집합에 속한 경우 -> 이미 어떤 이전 방문이 같은 집합으로 분류했지만 탐색결과 인접해있으므로 실패
                        return false;
                    }
                    else if (groups[curG][nextV] == false) { // 다음 정점이 현재 집합 다른 집합에 속한 경우 -> 이미 방문 + 다른 집합이 맞으므로 굳이 방문 필요 X
                        continue;
                    }
                }
            }

            return true;
        };

        string answer = "YES";
        for (int j = 1; j <= V; ++j) {
            if (visited[j] == true) continue;
            if (fnSolver(j) == false) {
                answer = "NO";
                break;
            }
        }

        cout << answer << "\n";

    }
}