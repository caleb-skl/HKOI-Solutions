// M223J Journey to Wrenally
// For a query (X, Y) we need the vertices lying on EVERY simple
// X-Y path, i.e. X, Y and the articulation vertices separating
// them. In the block-cut tree (bipartite: vertex nodes and
// biconnected-component nodes), the vertex nodes on the unique
// path between the X node and the Y node are exactly those
// vertices: any X-Y path must pass through the components on
// the tree path in order and through the articulation vertices
// joining them, while inside one component every vertex is
// avoidable. So each query is a path-maximum query (weights
// P_v on vertex nodes, 0 on component nodes) answered with
// binary lifting. Duplicate roads in the input do not change
// the set of simple paths, so edges are deduplicated first.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> P(N + 1);
    for (int i = 1; i <= N; i++) cin >> P[i];
    vector<pair<int,int>> edges;
    edges.reserve(M);
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        if (u > v) swap(u, v);
        edges.emplace_back(u, v);
    }
    sort(edges.begin(), edges.end());
    edges.erase(unique(edges.begin(), edges.end()), edges.end());
    int E = edges.size();
    vector<vector<pair<int,int>>> adj(N + 1);  // (to, edge id)
    for (int i = 0; i < E; i++) {
        auto [u, v] = edges[i];
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }
    // Iterative DFS for vertex-biconnected components (edge stack).
    vector<int> disc(N + 1, 0), low(N + 1, 0), parentV(N + 1, 0), parentE(N + 1, -1);
    int timer = 0;
    vector<int> estack;
    vector<vector<int>> comps;  // vertex lists
    struct Frame { int v; size_t idx; };
    for (int start = 1; start <= N; start++) {
        if (disc[start]) continue;
        disc[start] = low[start] = ++timer;
        vector<Frame> st = {{start, 0}};
        while (!st.empty()) {
            Frame& f = st.back();
            int v = f.v;
            if (f.idx < adj[v].size()) {
                auto [to, eid] = adj[v][f.idx++];
                if (eid == parentE[v]) continue;
                if (!disc[to]) {
                    estack.push_back(eid);
                    disc[to] = low[to] = ++timer;
                    parentV[to] = v;
                    parentE[to] = eid;
                    st.push_back({to, 0});
                } else if (disc[to] < disc[v]) {
                    estack.push_back(eid);
                    low[v] = min(low[v], disc[to]);
                }
            } else {
                st.pop_back();
                int p = parentV[v];
                if (p) {
                    if (low[v] >= disc[p]) {
                        // Pop the component containing edge (p, v).
                        vector<int> verts;
                        while (true) {
                            int e = estack.back(); estack.pop_back();
                            verts.push_back(edges[e].first);
                            verts.push_back(edges[e].second);
                            if (e == parentE[v]) break;
                        }
                        sort(verts.begin(), verts.end());
                        verts.erase(unique(verts.begin(), verts.end()), verts.end());
                        comps.push_back(move(verts));
                    }
                    low[p] = min(low[p], low[v]);
                }
            }
        }
    }
    // Isolated vertices form their own component.
    vector<char> inComp(N + 1, 0);
    for (auto& c : comps) for (int v : c) inComp[v] = 1;
    for (int v = 1; v <= N; v++) if (!inComp[v]) comps.push_back({v});
    int C = comps.size();
    int V = N + C;  // block-cut tree nodes: 0..N-1 vertices, N..N+C-1 components
    vector<vector<int>> tree(V);
    vector<long long> weight(V, 0);
    for (int v = 1; v <= N; v++) weight[v - 1] = P[v];
    for (int c = 0; c < C; c++) {
        for (int v : comps[c]) {
            tree[v - 1].push_back(N + c);
            tree[N + c].push_back(v - 1);
        }
    }
    const int LOG = 19;
    vector<array<int,19>> up(V);
    vector<array<long long,19>> mx(V);
    vector<int> depth(V, -1);
    // BFS from each tree root (graph is connected per the statement).
    for (int root = 0; root < V; root++) {
        if (depth[root] != -1) continue;
        depth[root] = 0;
        up[root].fill(root);
        mx[root].fill(weight[root]);
        vector<int> bfs = {root};
        for (size_t i = 0; i < bfs.size(); i++) {
            int u = bfs[i];
            for (int w : tree[u]) if (depth[w] == -1) {
                depth[w] = depth[u] + 1;
                up[w][0] = u;
                mx[w][0] = weight[w];
                for (int k = 1; k < LOG; k++) {
                    int mid = up[w][k - 1];
                    up[w][k] = up[mid][k - 1];
                    mx[w][k] = max(mx[w][k - 1], mx[mid][k - 1]);
                }
                bfs.push_back(w);
            }
        }
        up[root][0] = root;
        for (int k = 1; k < LOG; k++) { up[root][k] = root; mx[root][k] = weight[root]; }
    }
    auto query = [&](int a, int b) {
        long long ans = 0;
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++) if (diff & (1 << k)) {
            ans = max(ans, mx[a][k]);
            a = up[a][k];
        }
        if (a == b) return max(ans, weight[a]);
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[a][k] != up[b][k]) {
                ans = max(ans, mx[a][k]);
                ans = max(ans, mx[b][k]);
                a = up[a][k];
                b = up[b][k];
            }
        }
        // a and b are now children of their LCA.
        ans = max(ans, weight[a]);
        ans = max(ans, weight[b]);
        ans = max(ans, weight[up[a][0]]);
        return ans;
    };
    int Q;
    cin >> Q;
    string out;
    out.reserve(Q * 4);
    for (int i = 0; i < Q; i++) {
        int x, y;
        cin >> x >> y;
        out += to_string(query(x - 1, y - 1));
        out += '\n';
    }
    cout << out;
    return 0;
}
