// M24BJ Jumping Frog
// The frog starts with power 1. A jump moves exactly `power`
// cells in a cardinal direction; only the destination must be in
// bounds and not an obstacle (intermediate cells are not checked
// -- Sample 1's printed optimal path jumps over obstacle cells).
// Landing on a cell with value k lets the frog raise its power
// to k for free; power never decreases.
//
// State = (cell, power). Power-up edges cost 0 jumps, jump edges
// cost 1, so a 0-1 BFS over states gives the minimum number of
// jumps. Powers are restricted to 1 and the distinct cell values
// that can actually be used: a power above max(N, M) - 1 has no
// in-bounds destination in any direction and is a dead end, so
// such values are never taken.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, sx, sy, ex, ey;
    if (!(cin >> N >> M >> sx >> sy >> ex >> ey)) return 0;
    --sx; --sy; --ex; --ey;
    int C = N * M;
    vector<int> A(C);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) cin >> A[i * M + j];
    int maxDim = max(N, M);
    // Distinct usable power values: 1 and cell values in [2, maxDim).
    vector<int> powers = {1};
    {
        vector<int> vals;
        for (int v : A) if (v >= 2 && v < maxDim) vals.push_back(v);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        for (int v : vals) powers.push_back(v);
    }
    int P = (int)powers.size();
    unordered_map<int,int> powerIdx;
    powerIdx.reserve(P * 2);
    for (int i = 0; i < P; i++) powerIdx[powers[i]] = i;
    int start = sx * M + sy, target = ex * M + ey;
    const int INF = 1e9;
    // dist[cell * P + pi]
    vector<int> dist((size_t)C * P, INF);
    deque<pair<int,int>> dq;
    auto relax = [&](int cell, int pi, int d, bool front) {
        int &ref = dist[(size_t)cell * P + pi];
        if (d < ref) {
            ref = d;
            if (front) dq.emplace_front(cell, pi);
            else dq.emplace_back(cell, pi);
        }
    };
    relax(start, powerIdx[1], 0, true);
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    while (!dq.empty()) {
        auto [cell, pi] = dq.front(); dq.pop_front();
        int d = dist[(size_t)cell * P + pi];
        if (cell == target) { cout << d << "\n"; return 0; }
        int x = cell / M, y = cell % M;
        int p = powers[pi];
        // Power-up (free): raise power to this cell's value.
        int v = A[cell];
        if (v > p && v < maxDim) {
            auto it = powerIdx.find(v);
            if (it != powerIdx.end()) relax(cell, it->second, d, true);
        }
        // Jumps of length p (destination only is checked).
        for (int dir = 0; dir < 4; dir++) {
            int nx = x + dx[dir] * p, ny = y + dy[dir] * p;
            if (nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
            int nc = nx * M + ny;
            if (A[nc] == -1) continue;
            relax(nc, pi, d + 1, false);
        }
    }
    cout << -1 << "\n";
    return 0;
}
