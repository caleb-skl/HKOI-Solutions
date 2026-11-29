#include <bits/stdc++.h>
using namespace std;

// Introvert Leaving.
// The leaving cost of a cell is the minimum, over all routes to the outside
// of the grid, of the maximum noise on the route. With edge weights
// w(u, v) = max(A[u], A[v]), the leaving cost of v is the minimum
// bottleneck from v to any border cell (then out). Cell-to-cell
// bottlenecks are preserved by a minimum spanning tree of the grid graph,
// so init() builds that MST once (Kruskal) and gets the leaving costs
// themselves from a multi-source minimax Dijkstra from the border.
// A tunnel between p and q adds one edge to the graph; in the MST plus
// that edge, the new cost of v is
//   min( c(v), max(D(v,p), c(q)), max(D(v,q), c(p)) ),
// where c(.) is the old cost and D(x, y) is the maximum A on the MST path
// between x and y (endpoints included). leaving_costs evaluates this for
// all cells with two traversals of the MST: O(N*M) per query.

static int Gn, Gm, V;
static vector<int> Aval;
static vector<vector<pair<int,int>>> mst;
static vector<int> costv;
static long long total0 = 0;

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

void init(int N, int M, vector<vector<int>> A) {
    Gn = N; Gm = M;
    V = N * M;
    Aval.assign(V, 0);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            Aval[i * M + j] = A[i][j];
    auto id = [&](int i, int j) { return i * M + j; };
    // Minimum bottleneck spanning tree of the grid graph alone (cell-to-cell
    // bottlenecks D(., .) must not route through the outside).
    struct E { int w, u, v; };
    vector<E> edges;
    edges.reserve(2 * V);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (i + 1 < N) edges.push_back({max(A[i][j], A[i+1][j]), id(i,j), id(i+1,j)});
            if (j + 1 < M) edges.push_back({max(A[i][j], A[i][j+1]), id(i,j), id(i,j+1)});
        }
    }
    sort(edges.begin(), edges.end(), [](const E& a, const E& b) { return a.w < b.w; });
    DSU dsu(V);
    mst.assign(V, {});
    for (auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            mst[e.u].push_back({e.v, e.w});
            mst[e.v].push_back({e.u, e.w});
        }
    }
    // Leaving costs: multi-source minimax Dijkstra from the border cells.
    const int INF = INT_MAX;
    costv.assign(V, INF);
    using P = pair<int,int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (i == 0 || j == 0 || i == N - 1 || j == M - 1) {
                int v = id(i, j);
                if (A[i][j] < costv[v]) {
                    costv[v] = A[i][j];
                    pq.push({costv[v], v});
                }
            }
        }
    }
    const int di[4] = {1, -1, 0, 0};
    const int dj[4] = {0, 0, 1, -1};
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != costv[u]) continue;
        int i = u / M, j = u % M;
        for (int k = 0; k < 4; k++) {
            int ni = i + di[k], nj = j + dj[k];
            if (ni < 0 || nj < 0 || ni >= N || nj >= M) continue;
            int v = id(ni, nj);
            int nd = max(d, A[ni][nj]);
            if (nd < costv[v]) {
                costv[v] = nd;
                pq.push({nd, v});
            }
        }
    }
    total0 = 0;
    for (int v = 0; v < V; v++) total0 += costv[v];
}

static void bottleneckFrom(int src, vector<int>& d) {
    d.assign(V, -1);
    vector<int> st;
    st.push_back(src);
    d[src] = 0;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        for (auto [to, w] : mst[u]) {
            int nd = max(d[u], w);
            if (d[to] == -1 || nd < d[to]) {
                d[to] = nd;
                st.push_back(to);
            }
        }
    }
}

long long leaving_costs(int r0, int c0, int r1, int c1) {
    int p = r0 * Gm + c0;
    int q = r1 * Gm + c1;
    vector<int> dp, dq;
    bottleneckFrom(p, dp);
    bottleneckFrom(q, dq);
    long long ans = 0;
    int ap = Aval[p], aq = Aval[q];
    int cp = costv[p], cq = costv[q];
    for (int v = 0; v < V; v++) {
        int best = costv[v];
        int dvp = max({dp[v], Aval[v], ap});
        int cand = max(dvp, cq);
        if (cand < best) best = cand;
        int dvq = max({dq[v], Aval[v], aq});
        cand = max(dvq, cp);
        if (cand < best) best = cand;
        ans += best;
    }
    return ans;
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<int>> A(N, vector<int>(M));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) cin >> A[i][j];
    init(N, M, A);
    int Q;
    cin >> Q;
    while (Q--) {
        int r0, c0, r1, c1;
        cin >> r0 >> c0 >> r1 >> c1;
        cout << leaving_costs(r0, c0, r1, c1) << "\n";
    }
    return 0;
}
#endif
