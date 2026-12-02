// M1841 Treasure (function task)
// The grader provides oracle() and report(); the template's main()
// reads T and, for each test case, N, then calls solve().
//
// Strategy: query every cell on its own.  A 1x1 call costs
// 1 + 1 - x = 2 - x energy, so the total is 2*N^2 - (#treasures)
// <= 2*N^2, far below the score threshold (7/16)*N^4 + N^2 for every
// N >= 1 -- the naive strategy earns essentially full marks.
// (The sample explanation on the task page is internally inconsistent
// -- wrong oracle returns and energies -- but the energy formula
// 1 + S - X in the statement text is unambiguous.)
#include <bits/stdc++.h>
using namespace std;

int N;
int oracle(int r1, int r2, int c1, int c2); // provided by the grader
int report(int res[][1005]);                // provided by the grader

int solve() {
    static int res[1005][1005];
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++)
            res[i][j] = oracle(i, i, j, j);
    report(res);
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    for (int tc = 0; tc < T; tc++) {
        cin >> N;
        solve();
    }
    return 0;
}
