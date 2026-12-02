#include <bits/stdc++.h>
using namespace std;

// NP1823 Defend the Kingdom: minimum-cost vertex cover on a tree
// with up to 1e5 queries, each pinning two vertices.
// f[u][s] = min cost of u's subtree given u's state s.
// For a child v of u, E[v][s] = cost of u's side (u plus all
// child subtrees except v's) given u's state s; the jump matrix
// J[v] maps the DP pair at v to the pair at u:
//   D_u[0] = E[v][0] + D_v[1]
//   D_u[1] = E[v][1] + min(D_v[0], D_v[1])
// Binary lifting composes these 2x2 min-plus matrices up the
// tree, so a query lifts the two pinned vertices' DP pairs to
// their LCA, combines them there, and lifts the result to the
// root. O((n + m) log n).
const long long INF = (long long)4e14;
struct Mat { long long a[2][2]; };
Mat mul(const Mat &A, const Mat &B) { // apply B first, then A
    Mat C;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            C.a[i][j] = min(A.a[i][0] + B.a[0][j], A.a[i][1] + B.a[1][j]);
    return C;
}
const Mat IDENT = {{{0, INF}, {INF, 0}}};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("defense.in", "r", stdin)) return 0;
    if (!freopen("defense.out", "w", stdout)) return 0;
    int n, m;
    string type;
    if (!(cin >> n >> m >> type)) return 0;
    vector<long long> p(n + 1);
    for (int i = 1; i <= n; i++) cin >> p[i];
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    const int LOG = 18;
    vector<array<int,18>> up(n + 1);
    vector<int> depth(n + 1, 0), parent(n + 1, 0);
    vector<vector<int>> children(n + 1);
    vector<int> order;
    order.reserve(n);
    // iterative DFS from root 1
    vector<int> st = {1};
    parent[1] = 1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) if (v != parent[u]) {
            parent[v] = u;
            depth[v] = depth[u] + 1;
            children[u].push_back(v);
            st.push_back(v);
        }
    }
    vector<array<long long,2>> f(n + 1);
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        long long s0 = 0, s1 = p[u];
        for (int v : children[u]) {
            s0 += f[v][1];
            s1 += min(f[v][0], f[v][1]);
        }
        f[u] = {s0, s1};
    }
    // jump matrices
    vector<array<Mat,18>> J(n + 1);
    for (int u = 1; u <= n; u++) {
        up[u][0] = parent[u];
        if (u == 1) J[u][0] = IDENT;
        else {
            int par = parent[u];
            long long E0 = f[par][0] - f[u][1];
            long long E1 = f[par][1] - min(f[u][0], f[u][1]);
            J[u][0] = {{{INF, E0}, {E1, E1}}};
        }
    }
    for (int k = 1; k < LOG; k++)
        for (int u = 1; u <= n; u++) {
            int mid = up[u][k - 1];
            up[u][k] = up[mid][k - 1];
            J[u][k] = mul(J[mid][k - 1], J[u][k - 1]);
        }
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++) if (diff >> k & 1) a = up[a][k];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[a][k] != up[b][k]) { a = up[a][k]; b = up[b][k]; }
        return parent[a];
    };
    // lift node x up to ancestor anc (inclusive target): returns
    // the child of anc on the path (or x itself if x == anc is
    // not requested); separate helpers below.
    auto jumpNode = [&](int x, int targetDepth) {
        int diff = depth[x] - targetDepth;
        for (int k = 0; k < LOG; k++) if (diff >> k & 1) x = up[x][k];
        return x;
    };
    // apply jump matrices from x up to anc: transforms D pair
    auto liftVec = [&](int x, int anc, array<long long,2> D) {
        Mat acc = IDENT;
        int cur = x;
        for (int k = LOG - 1; k >= 0; k--) {
            int mid = up[cur][k];
            if (depth[mid] >= depth[anc]) {
                acc = mul(J[cur][k], acc);
                cur = mid;
            }
        }
        return array<long long,2>{ min(acc.a[0][0] + D[0], acc.a[0][1] + D[1]),
                                   min(acc.a[1][0] + D[0], acc.a[1][1] + D[1]) };
    };

    for (int qi = 0; qi < m; qi++) {
        int a, x, b, y;
        cin >> a >> x >> b >> y;
        int w = lca(a, b);
        // D pairs at the children of w (or none if the pin is at w)
        int ca = -1, cb = -1;
        array<long long,2> Da{0, 0}, Db{0, 0};
        if (a != w) {
            ca = jumpNode(a, depth[w] + 1);
            array<long long,2> pinv = f[a];
            pinv[1 - x] = INF;
            Da = liftVec(a, ca, pinv);
        }
        if (b != w) {
            cb = jumpNode(b, depth[w] + 1);
            array<long long,2> pinv = f[b];
            pinv[1 - y] = INF;
            Db = liftVec(b, cb, pinv);
        }
        array<long long,2> Dw = f[w];
        if (ca != -1) {
            Dw[0] += Da[1] - f[ca][1];
            Dw[1] += min(Da[0], Da[1]) - min(f[ca][0], f[ca][1]);
        }
        if (cb != -1) {
            Dw[0] += Db[1] - f[cb][1];
            Dw[1] += min(Db[0], Db[1]) - min(f[cb][0], f[cb][1]);
        }
        if (a == w) Dw[1 - x] = INF;
        if (b == w) Dw[1 - y] = INF;
        array<long long,2> Droot = liftVec(w, 1, Dw);
        long long ans = min(Droot[0], Droot[1]);
        if (ans >= INF / 2) cout << -1 << '\n';
        else cout << ans << '\n';
    }
    return 0;
}
