// M23BF Factory Maintenance
// Minimum dominating set on a connected graph with N vertices
// and N edges, i.e. a tree plus one extra edge (exactly one
// cycle). Tree DP with three states per vertex x:
//   A(x): x selected; children may be in any state.
//   B(x): x not selected but covered by at least one child;
//         children in states A/B, at least one in A.
//   C(x): x not selected and not covered by any child (the
//         parent must cover x); children all in state B.
// Branches hanging off the cycle are folded into per-cycle-vertex
// values f0 = A, f1 = B, f2 = C, and the cycle itself is solved
// by a small ring DP: a vertex in state 2 needs a cycle neighbour
// in state 0.
#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> adj(N);
    for (int i = 0; i < N; i++) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // Leaf stripping to find the cycle.
    vector<int> deg(N);
    vector<char> removed(N, 0);
    queue<int> q;
    for (int i = 0; i < N; i++) {
        deg[i] = (int)adj[i].size();
        if (deg[i] <= 1) q.push(i);
    }
    while (!q.empty()) {
        int v = q.front(); q.pop();
        if (removed[v]) continue;
        removed[v] = 1;
        for (int to : adj[v]) if (!removed[to]) {
            if (--deg[to] == 1) q.push(to);
        }
    }
    vector<char> onCycle(N, 0);
    for (int i = 0; i < N; i++) if (!removed[i]) onCycle[i] = 1;
    // Order the cycle.
    vector<int> cyc;
    int start = -1;
    for (int i = 0; i < N; i++) if (onCycle[i]) { start = i; break; }
    int prev = -1, cur = start;
    do {
        cyc.push_back(cur);
        int nxt = -1;
        for (int to : adj[cur]) if (onCycle[to] && to != prev) { nxt = to; break; }
        prev = cur;
        cur = nxt;
    } while (cur != start && cur != -1);
    int L = (int)cyc.size();
    // Parent relation towards the cycle; BFS order from cycle.
    vector<int> parent(N, -2);
    vector<int> order;
    order.reserve(N);
    queue<int> bfs;
    for (int c : cyc) { parent[c] = -1; bfs.push(c); }
    while (!bfs.empty()) {
        int v = bfs.front(); bfs.pop();
        order.push_back(v);
        for (int to : adj[v]) if (parent[to] == -2) {
            parent[to] = v;
            bfs.push(to);
        }
    }
    vector<array<int,3>> dp(N);  // A, B, C
    auto combine = [&](const vector<int> &children) {
        long long sumABC = 0, sumAB = 0, sumB = 0;
        bool hasCoveringChild = false;
        long long extraB = INF;
        for (int y : children) {
            int Ay = dp[y][0], By = dp[y][1], Cy = dp[y][2];
            sumABC += min({Ay, By, Cy});
            sumAB += min(Ay, By);
            sumB += By;
            if (Ay <= By) hasCoveringChild = true;
            extraB = min(extraB, (long long)Ay - min(Ay, By));
        }
        array<int,3> res;
        res[0] = (int)min<long long>(INF, 1 + sumABC);
        if (children.empty()) res[1] = INF;
        else res[1] = (int)min<long long>(INF, sumAB + (hasCoveringChild ? 0 : extraB));
        res[2] = (int)min<long long>(INF, sumB);
        return res;
    };
    // Non-cycle vertices in reverse BFS order.
    for (int i = N - 1; i >= 0; i--) {
        int v = order[i];
        if (onCycle[v]) continue;
        vector<int> children;
        for (int to : adj[v]) if (parent[to] == v) children.push_back(to);
        dp[v] = combine(children);
    }
    // Cycle vertices: children are their branch (non-cycle) neighbours.
    int K = L;
    vector<array<int,3>> f(K);
    for (int i = 0; i < K; i++) {
        int c = cyc[i];
        vector<int> children;
        for (int to : adj[c]) if (!onCycle[to] && parent[to] == c) children.push_back(to);
        f[i] = combine(children);
    }
    // Ring DP over states of c_0..c_{K-1}; dp[s0][s1][prev][cur],
    // where prev/cur are the states of positions pos-1 and pos.
    static int dpv[3][3][3][3], ndp[3][3][3][3];
    for (int a = 0; a < 3; a++) for (int b = 0; b < 3; b++)
        for (int c = 0; c < 3; c++) for (int d = 0; d < 3; d++)
            dpv[a][b][c][d] = INF;
    for (int s0 = 0; s0 < 3; s0++)
        for (int s1 = 0; s1 < 3; s1++) {
            long long val = (long long)f[0][s0] + f[1][s1];
            dpv[s0][s1][s0][s1] = (int)min<long long>(INF, val);
        }
    for (int pos = 2; pos < K; pos++) {
        for (int a = 0; a < 3; a++) for (int b = 0; b < 3; b++)
            for (int c = 0; c < 3; c++) for (int d = 0; d < 3; d++)
                ndp[a][b][c][d] = INF;
        for (int s0 = 0; s0 < 3; s0++) for (int s1 = 0; s1 < 3; s1++)
            for (int sp = 0; sp < 3; sp++) for (int sc = 0; sc < 3; sc++) {
                int cur = dpv[s0][s1][sp][sc];
                if (cur >= INF) continue;
                for (int t = 0; t < 3; t++) {
                    if (sc == 2 && sp != 0 && t != 0) continue;  // position pos-1 uncovered
                    long long val = (long long)cur + f[pos][t];
                    int &ref = ndp[s0][s1][sc][t];
                    ref = min(ref, (int)min<long long>(INF, val));
                }
            }
        memcpy(dpv, ndp, sizeof(dpv));
    }
    int ans = INF;
    for (int s0 = 0; s0 < 3; s0++) for (int s1 = 0; s1 < 3; s1++)
        for (int sp = 0; sp < 3; sp++) for (int sc = 0; sc < 3; sc++) {
            int cur = dpv[s0][s1][sp][sc];
            if (cur >= INF) continue;
            if (sc == 2 && sp != 0 && s0 != 0) continue;  // c_{K-1} uncovered
            if (s0 == 2 && sc != 0 && s1 != 0) continue;  // c_0 uncovered
            ans = min(ans, cur);
        }
    cout << ans << "\n";
    return 0;
}
