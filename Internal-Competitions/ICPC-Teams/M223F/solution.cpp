// M223F Flow
// Water enters cell (1, 1) from the top and follows the pipes;
// it wins iff its (deterministic, hence simple) path leaves the
// grid through the bottom of the last row. So we need a path
// from the entry of (1, 1) to a downward exit from row N that
// minimises the total rotation cost of the cells on the path:
// an I-pipe on the path must lie along the direction of travel
// (cost 0 if it already does, else 1), and an L-pipe must
// connect the entry and exit sides, which are perpendicular
// (cost = cyclic distance between the current and required
// orientations on the L1-L2-L3-L4 cycle, taking the smaller
// direction). Dijkstra over states (cell, heading) — the
// heading on entry to the cell — with 4 * N * M states.
// Pipe openings from the statement figure: L1 {top, right},
// L2 {bottom, right}, L3 {left, bottom}, L4 {left, top},
// I1 vertical, I2 horizontal.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    // type: 0..3 for L1..L4, 4 for I1 (vertical), 5 for I2 (horizontal)
    vector<vector<int>> tp(N, vector<int>(M));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            string p;
            cin >> p;
            if (p[0] == 'L') tp[i][j] = p[1] - '1';
            else tp[i][j] = (p[1] == '1' ? 4 : 5);
        }
    }
    // Directions: 0 = up, 1 = right, 2 = down, 3 = left.
    const int di[4] = {-1, 0, 1, 0};
    const int dj[4] = {0, 1, 0, -1};
    // L orientation index (0-based) for an unordered pair of
    // adjacent sides {s1, s2}: pairs are encoded s1 * 4 + s2.
    auto lIndex = [&](int s1, int s2) {
        int a = min(s1, s2), b = max(s1, s2);
        // {0,1}=L1, {1,2}=L2, {2,3}=L3, {0,3}=L4
        if (a == 0 && b == 1) return 0;
        if (a == 1 && b == 2) return 1;
        if (a == 2 && b == 3) return 2;
        return 3;  // {0, 3}
    };
    const int INF = 1e9;
    vector<int> dist((size_t)N * M * 4, INF);
    auto idx = [&](int i, int j, int d) { return ((size_t)i * M + j) * 4 + d; };
    using Node = tuple<int,int,int,int>;  // (cost, i, j, dir)
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    dist[idx(0, 0, 2)] = 0;
    pq.emplace(0, 0, 0, 2);
    int answer = INF;
    while (!pq.empty()) {
        auto [cost, i, j, dir] = pq.top(); pq.pop();
        if (cost != dist[idx(i, j, dir)]) continue;
        if (cost >= answer) continue;
        int entrySide = (dir + 2) % 4;
        int t = tp[i][j];
        if (t == 4 || t == 5) {
            // Straight pipe: continue in the same direction.
            bool needVert = (dir == 0 || dir == 2);
            bool curVert = (t == 4);
            int nc = cost + (needVert == curVert ? 0 : 1);
            if (dir == 2 && i == N - 1) {
                answer = min(answer, nc);
            } else {
                int ni = i + di[dir], nj = j + dj[dir];
                if (ni >= 0 && ni < N && nj >= 0 && nj < M && nc < dist[idx(ni, nj, dir)]) {
                    dist[idx(ni, nj, dir)] = nc;
                    pq.emplace(nc, ni, nj, dir);
                }
            }
        } else {
            // Elbow pipe: exit through one of the two sides
            // perpendicular to the entry side.
            for (int nd : {(dir + 1) % 4, (dir + 3) % 4}) {
                int need = lIndex(entrySide, nd);
                int dd = abs(t - need);
                int nc = cost + min(dd, 4 - dd);
                if (nd == 2 && i == N - 1) {
                    answer = min(answer, nc);
                } else {
                    int ni = i + di[nd], nj = j + dj[nd];
                    if (ni >= 0 && ni < N && nj >= 0 && nj < M && nc < dist[idx(ni, nj, nd)]) {
                        dist[idx(ni, nj, nd)] = nc;
                        pq.emplace(nc, ni, nj, nd);
                    }
                }
            }
        }
    }
    cout << (answer == INF ? -1 : answer) << "\n";
    return 0;
}
