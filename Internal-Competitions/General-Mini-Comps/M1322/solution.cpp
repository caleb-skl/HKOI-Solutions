// M1322 Can We Build This One
// Query: edge i, its cost lowered to x (x < original). Can edge i
// belong to some minimum spanning tree of the modified graph?
// Fix any MST T of the original graph. If edge i = (a, b) is given
// cost x, it belongs to some MST of the modified graph iff
// x <= (maximum edge weight on the a-b path in T): swapping it
// against a heaviest path edge gives an MST containing it when the
// inequality holds, and the cycle property excludes it otherwise.
// (For i in T the path is the edge itself, so the rule covers it.)
// N <= 1000, so all-pairs path maxima in T are precomputed by a DFS
// from every vertex.
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, r;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n); r.assign(n, 0); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, Q;
    if (!(cin >> N >> M >> Q)) return 0;
    struct E { int a, b; long long c; };
    vector<E> edges(M);
    for (int i = 0; i < M; i++) {
        cin >> edges[i].a >> edges[i].b >> edges[i].c;
        --edges[i].a; --edges[i].b;
    }
    vector<int> ord(M);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int x, int y) { return edges[x].c < edges[y].c; });
    DSU dsu(N);
    vector<vector<pair<int, long long>>> tree(N);
    for (int id : ord) {
        if (dsu.unite(edges[id].a, edges[id].b)) {
            tree[edges[id].a].push_back({edges[id].b, edges[id].c});
            tree[edges[id].b].push_back({edges[id].a, edges[id].c});
        }
    }
    const long long NEG = (long long)-4e18;
    vector<vector<long long>> mx(N, vector<long long>(N, NEG));
    vector<int> st;
    vector<long long> best(N);
    vector<char> vis(N);
    for (int s = 0; s < N; s++) {
        fill(vis.begin(), vis.end(), 0);
        st.clear();
        st.push_back(s);
        vis[s] = 1;
        best[s] = NEG;
        size_t head = 0;
        // iterative DFS carrying the running max
        vector<pair<int, long long>> stack2 = {{s, NEG}};
        vis[s] = 1;
        while (!stack2.empty()) {
            auto [v, cur] = stack2.back(); stack2.pop_back();
            best[v] = cur;
            for (auto [to, w] : tree[v]) {
                if (!vis[to]) {
                    vis[to] = 1;
                    stack2.push_back({to, max(cur, w)});
                }
            }
        }
        for (int t = 0; t < N; t++) mx[s][t] = best[t];
    }
    for (int i = 0; i < Q; i++) {
        int id; long long x;
        cin >> id >> x;
        --id;
        int a = edges[id].a, b = edges[id].b;
        bool yes = (a != b) && (x <= mx[a][b]);
        cout << (yes ? "Yes" : "No") << "\n";
    }
    return 0;
}
