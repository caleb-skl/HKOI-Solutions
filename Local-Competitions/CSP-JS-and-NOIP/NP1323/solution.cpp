#include <bits/stdc++.h>
using namespace std;

// NP1323: only the blank and the target piece matter; all
// other pieces are identical filler. Any solution splits
// into segments between consecutive moves of the target
// piece. To push the target from s into a neighbouring
// cell s', the blank must first travel from its current
// cell e to s' through the movable graph G with s removed
// (the target blocks its own cell), then swap once: cost
// dist_{G-s}(e, s') + 1, after which the blank sits at s.
// So a whole game is a shortest path over "macro states"
// (prev, curr) = ordered adjacent pairs meaning the target
// just moved prev -> curr and the blank is at prev.
//
// Precomputation: for every directed edge (s -> s'), one
// BFS in G - s starting at s' gives dist_{G-s}(s', .) for
// every possible blank position: at most 2E BFS runs.
// Per query: Dijkstra over the macro states (initial moves
// from (S, E) included), answer = min distance among
// states (., T); 0 if S == T; -1 if unreachable.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("puzzle.in", "r", stdin)) return 0;
    if (!freopen("puzzle.out", "w", stdout)) return 0;
    int n, m, q;
    if (!(cin >> n >> m >> q)) return 0;
    vector<vector<int>> cell(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> cell[i][j];
    vector<vector<int>> queries(q, vector<int>(6));
    for (int i = 0; i < q; i++)
        for (int j = 0; j < 6; j++) cin >> queries[i][j];
    // ids for movable cells
    vector<vector<int>> id(n, vector<int>(m, -1));
    int V = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (cell[i][j] == 1) id[i][j] = V++;
    vector<vector<int>> adj(V);
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    vector<pair<int, int>> coord(V);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (id[i][j] >= 0) coord[id[i][j]] = {i, j};
    for (int v = 0; v < V; v++) {
        auto [r, c] = coord[v];
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
            if (id[nr][nc] >= 0) adj[v].push_back(id[nr][nc]);
        }
    }
    // directed edge slots
    vector<vector<int>> slot(V, vector<int>(V, -1));
    vector<pair<int, int>> edges;  // (from, to)
    for (int u = 0; u < V; u++) {
        for (int v : adj[u]) {
            slot[u][v] = (int)edges.size();
            edges.push_back({u, v});
        }
    }
    int E2 = edges.size();
    const int INF = 1e9;
    // dists[slot][x] = dist in G - from, starting at to, to cell x
    vector<vector<int>> dists(E2, vector<int>(V, INF));
    vector<int> bfsq(V);
    for (int e = 0; e < E2; e++) {
        int from = edges[e].first, to = edges[e].second;
        auto& D = dists[e];
        int head = 0, tail = 0;
        D[to] = 0;
        bfsq[tail++] = to;
        while (head < tail) {
            int u = bfsq[head++];
            for (int w : adj[u]) {
                if (w == from) continue;
                if (D[w] == INF) {
                    D[w] = D[u] + 1;
                    bfsq[tail++] = w;
                }
            }
        }
    }
    // answer queries
    for (int i = 0; i < q; i++) {
        int EX = queries[i][0] - 1, EY = queries[i][1] - 1;
        int SX = queries[i][2] - 1, SY = queries[i][3] - 1;
        int TX = queries[i][4] - 1, TY = queries[i][5] - 1;
        int idE = (EX >= 0 && EX < n && EY >= 0 && EY < m) ? id[EX][EY] : -1;
        int idS = (SX >= 0 && SX < n && SY >= 0 && SY < m) ? id[SX][SY] : -1;
        int idT = (TX >= 0 && TX < n && TY >= 0 && TY < m) ? id[TX][TY] : -1;
        if (idS < 0 || idT < 0 || idE < 0) {
            // only sensible case: piece already on the target
            cout << (idS >= 0 && idS == idT ? 0 : -1) << "\n";
            continue;
        }
        if (idS == idT) {
            cout << 0 << "\n";
            continue;
        }
        vector<int> dist(E2, INF);
        using pii = pair<int, int>;
        priority_queue<pii, vector<pii>, greater<pii>> pq;
        for (int nxt : adj[idS]) {
            int sl = slot[idS][nxt];
            int d = dists[sl][idE];
            if (d < INF && d + 1 < dist[sl]) {
                dist[sl] = d + 1;
                pq.push({dist[sl], sl});
            }
        }
        while (!pq.empty()) {
            auto [du, sl] = pq.top(); pq.pop();
            if (du != dist[sl]) continue;
            int prev = edges[sl].first, curr = edges[sl].second;
            for (int nxt : adj[curr]) {
                int nsl = slot[curr][nxt];
                int d = dists[nsl][prev];
                if (d < INF && du + d + 1 < dist[nsl]) {
                    dist[nsl] = du + d + 1;
                    pq.push({dist[nsl], nsl});
                }
            }
        }
        int ans = INF;
        for (int prev : adj[idT]) {
            int sl = slot[prev][idT];
            ans = min(ans, dist[sl]);
        }
        cout << (ans >= INF ? -1 : ans) << "\n";
    }
    return 0;
}
