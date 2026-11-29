#include <bits/stdc++.h>
using namespace std;

// Marathon: dynamic forest on a fixed tree (edges toggle light/heavy),
// queries ask for the eccentricity of a node inside its light component.
// The farthest node from x in a tree is an endpoint of the component's
// diameter, so it suffices to maintain component diameters under edge
// toggles. Solved offline: each road's light intervals are added to a
// segment tree over time, and a DFS over that tree maintains the forest
// with a rollback DSU (distances from binary-lifting LCA on the static
// tree).

namespace {

struct LCA {
    int n, LOG;
    vector<array<int, 19>> up; // 2^19 > 2*10^5
    vector<int> depth;
    vector<long long> distW;
    LCA() {}
    LCA(const vector<vector<pair<int, int>>>& adj) { init(adj); }
    void init(const vector<vector<pair<int, int>>>& adj) {
        n = (int)adj.size();
        LOG = 19;
        up.assign(n, {});
        depth.assign(n, 0);
        distW.assign(n, 0);
        vector<int> parent(n, -1);
        vector<int> order;
        order.reserve(n);
        // iterative DFS from 0
        vector<int> stack = {0};
        parent[0] = 0;
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            order.push_back(u);
            for (auto [v, w] : adj[u])
                if (v != parent[u]) {
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    distW[v] = distW[u] + w;
                    stack.push_back(v);
                }
        }
        for (int u = 0; u < n; u++) up[u][0] = parent[u];
        for (int k = 1; k < LOG; k++)
            for (int u = 0; u < n; u++) up[u][k] = up[up[u][k - 1]][k - 1];
    }
    int lca(int a, int b) const {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++)
            if (diff >> k & 1) a = up[a][k];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[a][k] != up[b][k]) {
                a = up[a][k];
                b = up[b][k];
            }
        return up[a][0];
    }
    long long dist(int a, int b) const {
        int w = lca(a, b);
        return distW[a] + distW[b] - 2 * distW[w];
    }
};

struct RollbackDSU {
    struct Change {
        int child, parent, da, db, sz;
        bool merged;
    };
    vector<int> p, sz, da, db;
    vector<Change> hist;
    RollbackDSU(int n = 0) { init(n); }
    void init(int n) {
        p.resize(n);
        sz.assign(n, 1);
        da.resize(n);
        db.resize(n);
        iota(p.begin(), p.end(), 0);
        iota(da.begin(), da.end(), 0);
        iota(db.begin(), db.end(), 0);
    }
    int find(int x) const {
        while (p[x] != x) x = p[x];
        return x;
    }
    void unite(int a, int b, const LCA& lca) {
        a = find(a);
        b = find(b);
        if (a == b) {
            hist.push_back({-1, -1, 0, 0, 0, false});
            return;
        }
        if (sz[a] < sz[b]) swap(a, b);
        hist.push_back({b, a, da[a], db[a], sz[a], true});
        int cand[4] = {da[a], db[a], da[b], db[b]};
        int bestA = cand[0], bestB = cand[0];
        long long bestD = -1;
        for (int i = 0; i < 4; i++)
            for (int j = i + 1; j < 4; j++) {
                long long d = lca.dist(cand[i], cand[j]);
                if (d > bestD) {
                    bestD = d;
                    bestA = cand[i];
                    bestB = cand[j];
                }
            }
        da[a] = bestA;
        db[a] = bestB;
        p[b] = a;
        sz[a] += sz[b];
    }
    int snapshot() const { return (int)hist.size(); }
    void rollback(int snap) {
        while ((int)hist.size() > snap) {
            Change c = hist.back();
            hist.pop_back();
            if (!c.merged) continue;
            da[c.parent] = c.da;
            db[c.parent] = c.db;
            sz[c.parent] = c.sz;
            p[c.child] = c.child;
        }
    }
};

int N, Q;
vector<int> U, V, W, T, X;
vector<long long> answer;
vector<vector<int>> seg; // segment tree over event indices -> road indices
LCA lca;
RollbackDSU dsu;

void segAdd(int node, int l, int r, int ql, int qr, int road) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) {
        seg[node].push_back(road);
        return;
    }
    int mid = (l + r) / 2;
    segAdd(node * 2, l, mid, ql, qr, road);
    segAdd(node * 2 + 1, mid, r, ql, qr, road);
}

void segDfs(int node, int l, int r) {
    int snap = dsu.snapshot();
    for (int road : seg[node]) dsu.unite(U[road], V[road], lca);
    if (r - l == 1) {
        if (T[l] == 2) {
            int x = X[l];
            int root = dsu.find(x);
            answer[l] = max(lca.dist(x, dsu.da[root]), lca.dist(x, dsu.db[root]));
        }
    } else {
        int mid = (l + r) / 2;
        segDfs(node * 2, l, mid);
        segDfs(node * 2 + 1, mid, r);
    }
    dsu.rollback(snap);
}

} // namespace

vector<long long> marathon(int n_, int q_, vector<int> U_, vector<int> V_,
                           vector<int> W_, vector<int> T_, vector<int> X_) {
    N = n_;
    Q = q_;
    U = move(U_);
    V = move(V_);
    W = move(W_);
    T = move(T_);
    X = move(X_);
    vector<vector<pair<int, int>>> adj(N);
    for (int i = 0; i < N - 1; i++) {
        adj[U[i]].push_back({V[i], W[i]});
        adj[V[i]].push_back({U[i], W[i]});
    }
    lca.init(adj);
    dsu.init(N);
    answer.assign(Q, 0);
    seg.assign(4 * max(1, Q), {});
    // light intervals per road
    vector<int> start(N - 1, -1);
    vector<char> active(N - 1, 0);
    for (int i = 0; i < Q; i++) {
        if (T[i] == 1) {
            int e = X[i];
            if (!active[e]) {
                active[e] = 1;
                start[e] = i;
            } else {
                active[e] = 0;
                if (start[e] < i) segAdd(1, 0, Q, start[e], i, e);
            }
        }
    }
    for (int e = 0; e < N - 1; e++)
        if (active[e] && start[e] < Q) segAdd(1, 0, Q, start[e], Q, e);
    if (Q > 0) segDfs(1, 0, Q);
    vector<long long> out;
    for (int i = 0; i < Q; i++)
        if (T[i] == 2) out.push_back(answer[i]);
    return out;
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> U, V, W;
    for (int i = 0; i < n - 1; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        U.push_back(u);
        V.push_back(v);
        W.push_back(w);
    }
    int q;
    cin >> q;
    vector<int> T(q), X(q);
    for (int i = 0; i < q; i++) cin >> T[i] >> X[i];
    vector<long long> ans = marathon(n, q, U, V, W, T, X);
    for (long long a : ans) cout << a << "\n";
    return 0;
}
#endif
