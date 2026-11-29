#include <bits/stdc++.h>
using namespace std;

// M2413 Travelling by Bus. Dijkstra over stops (waiting is allowed
// and buses are FIFO, so earliest-arrival Dijkstra is valid). Route
// r departs x_r at times d_r + m*k_r (any integer m) and passes a
// node u on its path at those times plus dist(x_r, u); boarding at u
// at time t means taking the smallest such passing time >= t and
// riding to any later node v on the path, arriving at
// passing_time + dist(u, v). When a node is finalised, every route
// through it is relaxed along the rest of its path. Route paths are
// enumerated explicitly at input time, so the running time is
// proportional to the total path length in the worst case.

static long long ceil_div(long long a, long long b) { // b > 0
    if (b < 0) a = -a, b = -b;
    if (a >= 0) return (a + b - 1) / b;
    return a / b; // C++ truncates toward zero = ceil for a < 0
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, B;
    if (!(cin >> N >> B)) return 0;
    vector<vector<pair<int, long long>>> adj(N + 1);
    struct EdgeInfo { int u, v; long long w; };
    vector<EdgeInfo> edges;
    for (int i = 0; i < N - 1; i++) {
        int u, v; long long w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edges.push_back({u, v, w});
    }
    // parent / depth / distance from root (root = 1), iterative DFS
    vector<int> parent(N + 1, 0), depth(N + 1, 0), pw(N + 1, 0);
    vector<long long> distRoot(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    order.push_back(1);
    parent[1] = -1;
    for (size_t i = 0; i < order.size(); i++) {
        int u = order[i];
        for (auto [to, w] : adj[u]) if (to != parent[u]) {
            parent[to] = u; depth[to] = depth[u] + 1; pw[to] = (int)w; distRoot[to] = distRoot[u] + w;
            order.push_back(to);
        }
    }
    auto lca = [&](int a, int b) {
        while (depth[a] > depth[b]) a = parent[a];
        while (depth[b] > depth[a]) b = parent[b];
        while (a != b) { a = parent[a]; b = parent[b]; }
        return a;
    };
    function<long long(int, int)> treeDist = [&](int a, int b) {
        int w = lca(a, b);
        return distRoot[a] + distRoot[b] - 2 * distRoot[w];
    };
    struct Route { vector<int> path; vector<long long> cum; long long k, d; };
    vector<Route> routes(B);
    vector<vector<pair<int, int>>> through(N + 1); // node -> (route id, index in path)
    for (int r = 0; r < B; r++) {
        int x, y; long long k, d;
        cin >> x >> y >> k >> d;
        int w = lca(x, y);
        vector<int> up, down;
        for (int cur = x; cur != w; cur = parent[cur]) up.push_back(cur);
        up.push_back(w);
        for (int cur = y; cur != w; cur = parent[cur]) down.push_back(cur);
        reverse(down.begin(), down.end());
        vector<int> path = up;
        path.insert(path.end(), down.begin(), down.end());
        vector<long long> cum(path.size(), 0);
        for (size_t i = 1; i < path.size(); i++) cum[i] = cum[i - 1] + treeDist(path[i - 1], path[i]);
        routes[r] = {path, cum, k, d};
        for (size_t i = 0; i < path.size(); i++) through[path[i]].push_back({r, (int)i});
    }
    int S, T;
    cin >> S >> T;
    const long long INF = (long long)4e18;
    vector<long long> dist(N + 1, INF);
    vector<char> done(N + 1, 0);
    dist[S] = 0;
    using pli = pair<long long, int>;
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    pq.push({0, S});
    while (!pq.empty()) {
        auto [t, u] = pq.top(); pq.pop();
        if (done[u]) continue;
        done[u] = 1;
        if (u == T) break;
        for (auto [r, idx] : through[u]) {
            const Route &rt = routes[r];
            if (idx + 1 >= (int)rt.path.size()) continue;
            long long m = ceil_div(t - rt.cum[idx] - rt.d, rt.k); // tau = d + m*k >= t - cum
            __int128 board = (__int128)rt.d + (__int128)m * rt.k + rt.cum[idx];
            for (size_t j = idx + 1; j < rt.path.size(); j++) {
                int v = rt.path[j];
                if (done[v]) continue;
                __int128 arr = board + (rt.cum[j] - rt.cum[idx]);
                if (arr < dist[v]) {
                    dist[v] = arr > INF ? INF : (long long)arr;
                    pq.push({dist[v], v});
                }
            }
        }
    }
    if (dist[T] >= INF / 2) cout << -1 << "\n";
    else cout << dist[T] << "\n";
    return 0;
}
