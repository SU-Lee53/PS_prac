/*
N-Queen https://acmicpc.net/problem/9663
시간 제한	메모리 제한	제출	정답	맞힌 사람	정답 비율
10 초	128 MB	152676	75500	48440	47.735%
문제
N-Queen 문제는 크기가 N × N인 체스판 위에 퀸 N개를 서로 공격할 수 없게 놓는 문제이다.

N이 주어졌을 때, 퀸을 놓는 방법의 수를 구하는 프로그램을 작성하시오.

입력
첫째 줄에 N이 주어진다. (1 ≤ N < 15)

출력
첫째 줄에 퀸 N개를 서로 공격할 수 없게 놓는 경우의 수를 출력한다.

예제 입력 1
8
예제 출력 1
92
*/

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int answer = 0;

bool isValid(const vector<vector<bool>>& b, int nr, int nc)
{
    if (any_of(b[nr].begin(), b[nr].end(), [](bool b) { return b == true; })) {
        return false;
    }

    for (int cr = nr - 1, cc = nc - 1; cr >= 0 and cc >= 0; --cr, --cc) {
        if (b[cr][cc] == true) return false;
    }

    for (int cr = nr + 1, cc = nc + 1; cr < b.size() and cc < b.size(); ++cr, ++cc) {
        if (b[cr][cc] == true) return false;
    }

    for (int cr = nr + 1, cc = nc - 1; cr < b.size() and cc >= 0; ++cr, --cc) {
        if (b[cr][cc] == true) return false;
    }

    for (int cr = nr - 1, cc = nc + 1; cr >= 0 and cc < b.size(); --cr, ++cc) {
        if (b[cr][cc] == true) return false;
    }

    return true;
}


void solve(vector<vector<bool>>& b, int N, int curC)
{
    if (curC == N) {
        answer++;
        return;
    }

    for (int r = 0; r < b.size(); ++r) {
        if (isValid(b, r, curC)) {
            b[r][curC] = true;
            solve(b, N, curC + 1);
            b[r][curC] = false;
        }
    }
}

int main()
{
    int N; cin >> N;
    vector<vector<bool>> board(N, vector<bool>(N, false));
    solve(board, N, 0);
    cout << answer;

}