#include <bits/stdc++.h>
using namespace std;
const long long INF64 = (long long)4e18;

// NP1713: count walks from 1 to N of length <= d + K, d the
// shortest 1->N distance; -1 if infinitely many.
// With dist1[] from node 1, an edge (a, b, c) has reduced cost
// chat = dist1[a] + c - dist1[b] >= 0, and any walk from 1 to
// N has length d + (sum of chat over its edges) (telescoping).
// So count walks with total reduced cost <= K in the state
// graph (v, s), s = remaining budget. F(v, s) = [v == N] +
// sum over edges (v->b, chat <= s) of F(b, s - chat); a cycle
// in the reachable part of this graph (necessarily all-zero
// reduced cost) means infinitely many walks -> -1. States
// with slack0(v) = dist1[v] + distN[v] - d > s can never reach
// N within budget and are pruned.

vector<long long> dijkstra(int n, const vector<vector<pair<int, long long>>> &adj, int src) {
    vector<long long> dist(n + 1, INF64);
    dist[src] = 0;
    using pli = pair<long long, int>;
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du != dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[v] > du + w) {
                dist[v] = du + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("park.in", "r", stdin)) return 0;
    if (!freopen("park.out", "w", stdout)) return 0;
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N, M, K;
        long long P;
        cin >> N >> M >> K >> P;
        vector<vector<pair<int, long long>>> adj(N + 1), radj(N + 1);
        struct E { int a, b; long long c; };
        vector<E> edges;
        edges.reserve(M);
        for (int i = 0; i < M; i++) {
            int a, b; long long c;
            cin >> a >> b >> c;
            adj[a].push_back({b, c});
            radj[b].push_back({a, c});
            edges.push_back({a, b, c});
        }
        vector<long long> dist1 = dijkstra(N, adj, 1);
        vector<long long> distN = dijkstra(N, radj, N);
        long long d = dist1[N];
        if (d == INF64) {
            cout << 0 << "\n";
            continue;
        }
        vector<long long> slack0(N + 1, INF64);
        for (int v = 1; v <= N; v++)
            if (dist1[v] != INF64 && distN[v] != INF64)
                slack0[v] = dist1[v] + distN[v] - d;
        vector<vector<pair<int, int>>> rel(N + 1);  // (to, chat), chat <= K
        for (auto &e : edges) {
            if (dist1[e.a] == INF64 || dist1[e.b] == INF64 || distN[e.b] == INF64) continue;
            __int128 ch = (__int128)dist1[e.a] + e.c - dist1[e.b];
            if (ch < 0 || ch > K) continue;
            rel[e.a].push_back({e.b, (int)ch});
        }
        int S = K + 1;
        vector<char> colour((N + 1) * (size_t)S, 0);
        vector<long long> dpv((N + 1) * (size_t)S, 0);
        auto IDX = [&](int v, int s) -> size_t { return (size_t)v * S + s; };
        struct Frame { int v, s; size_t ei; __int128 acc; };
        vector<Frame> stack;
        bool infinite = false;
        colour[IDX(1, K)] = 1;
        stack.push_back({1, K, 0, (1 == N) ? 1 : 0});
        while (!stack.empty() && !infinite) {
            Frame &f = stack.back();
            if (f.ei < rel[f.v].size()) {
                auto [to, ch] = rel[f.v][f.ei++];
                if (ch > f.s) continue;
                int ns = f.s - ch;
                if (slack0[to] > ns) continue;
                size_t ci = IDX(to, ns);
                if (colour[ci] == 2) {
                    f.acc += dpv[ci];
                } else if (colour[ci] == 1) {
                    infinite = true;
                } else {
                    colour[ci] = 1;
                    stack.push_back({to, ns, 0, (to == N) ? 1 : 0});
                }
            } else {
                size_t myIdx = IDX(f.v, f.s);
                dpv[myIdx] = (P == 0) ? 0 : (long long)(f.acc % P);
                colour[myIdx] = 2;
                long long myVal = dpv[myIdx];
                stack.pop_back();
                if (!stack.empty()) stack.back().acc += myVal;
            }
        }
        if (infinite) cout << -1 << "\n";
        else cout << dpv[IDX(1, K)] % (P ? P : 1) << "\n";
    }
    return 0;
}
