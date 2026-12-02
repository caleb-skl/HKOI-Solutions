// M1127 Minimum Spanning Tree
// Kruskal's algorithm: sort the edges by weight and add each edge
// that joins two different components (disjoint-set union).  N and
// M up to 1e6, weights up to 1e9, so the total (up to ~1e15) needs
// 64 bits.  The statement does not cover disconnected graphs; if
// the graph is disconnected this outputs the weight of the minimum
// spanning forest.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    struct Edge { int u, v; int w; };
    vector<Edge> edges;
    edges.reserve(M);
    for (int i = 0; i < M; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        edges.push_back({u - 1, v - 1, w});
    }
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });
    vector<int> parent(N), rnk(N, 0);
    iota(parent.begin(), parent.end(), 0);
    function<int(int)> find = [&](int x) {
        int root = x;
        while (parent[root] != root) root = parent[root];
        while (parent[x] != x) { int nxt = parent[x]; parent[x] = root; x = nxt; }
        return root;
    };
    long long total = 0;
    for (const auto& e : edges) {
        int ru = find(e.u), rv = find(e.v);
        if (ru == rv) continue;
        if (rnk[ru] < rnk[rv]) swap(ru, rv);
        parent[rv] = ru;
        if (rnk[ru] == rnk[rv]) rnk[ru]++;
        total += e.w;
    }
    cout << total << "\n";
    return 0;
}
