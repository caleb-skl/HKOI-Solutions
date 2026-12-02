// M2135 Fall Guys
// In round i you must end on a cell showing fruit F_i on that
// round's board; moving between rounds costs Manhattan
// distance. DP over rounds: dp_i(cell) = minimum total steps
// ending round i on that cell, with transitions from every
// cell of the previous round's fruit set (at most 900 x 900
// per round, N <= 100 rounds). Parent pointers reconstruct
// one optimal route.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, Sr, Sc;
    if (!(cin >> N >> M >> Sr >> Sc)) return 0;
    --Sr; --Sc;
    vector<vector<string>> boards(N, vector<string>(M));
    for (int i = 0; i < N; i++)
        for (int r = 0; r < M; r++) cin >> boards[i][r];
    vector<char> F(N);
    for (int i = 0; i < N; i++) {
        char c;
        cin >> c;
        F[i] = c;
    }
    const int INF = 1e9;
    vector<vector<int>> dp(M, vector<int>(M, INF)), ndp(M, vector<int>(M, INF));
    for (int r = 0; r < M; r++)
        for (int c = 0; c < M; c++)
            if (boards[0][r][c] == F[0])
                dp[r][c] = abs(r - Sr) + abs(c - Sc);
    vector<vector<pair<short,short>>> par(N);
    for (int i = 0; i < N; i++) par[i].assign(M * M, {-1, -1});
    for (int i = 1; i < N; i++) {
        for (int r = 0; r < M; r++) fill(ndp[r].begin(), ndp[r].end(), INF);
        for (int r = 0; r < M; r++) {
            for (int c = 0; c < M; c++) {
                if (boards[i][r][c] != F[i]) continue;
                for (int pr = 0; pr < M; pr++) {
                    for (int pc = 0; pc < M; pc++) {
                        if (dp[pr][pc] == INF) continue;
                        int cand = dp[pr][pc] + abs(r - pr) + abs(c - pc);
                        if (cand < ndp[r][c]) {
                            ndp[r][c] = cand;
                            par[i][r * M + c] = {(short)pr, (short)pc};
                        }
                    }
                }
            }
        }
        dp.swap(ndp);
    }
    int best = INF, br = -1, bc = -1;
    for (int r = 0; r < M; r++)
        for (int c = 0; c < M; c++)
            if (dp[r][c] < best) { best = dp[r][c]; br = r; bc = c; }
    vector<pair<int,int>> route(N);
    route[N - 1] = {br, bc};
    for (int i = N - 1; i >= 1; i--) {
        auto [pr, pc] = par[i][route[i].first * M + route[i].second];
        route[i - 1] = {pr, pc};
    }
    cout << best << "\n";
    for (int i = 0; i < N; i++)
        cout << route[i].first + 1 << ' ' << route[i].second + 1 << "\n";
    return 0;
}
