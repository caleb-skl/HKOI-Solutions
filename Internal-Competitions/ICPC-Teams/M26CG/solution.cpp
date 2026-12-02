// M26CG Game of XOR
// With prefix xors P[0] = 0, P[i] = A[1] ^ ... ^ A[i], each query
// A[L] ^ ... ^ A[R] = X becomes P[R] ^ P[L-1] = X. That is a system
// of xor equations on a graph with N+1 vertices, solved with a
// weighted disjoint-set union (xor distance to the root). Every
// P[i] is an xor of X values, hence < 2^30, and so is every
// A[i] = P[i] ^ P[i-1].
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, xr, sz;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        p.resize(n);
        xr.assign(n, 0);
        sz.assign(n, 1);
        iota(p.begin(), p.end(), 0);
    }
    pair<int, int> find(int x) {
        if (p[x] == x) return {x, 0};
        auto res = find(p[x]);
        p[x] = res.first;
        xr[x] ^= res.second;
        return {p[x], xr[x]};
    }
    // Enforce val[a] ^ val[b] = w. Returns false if contradictory.
    bool unite(int a, int b, int w) {
        auto ra = find(a), rb = find(b);
        int pa = ra.first, pb = rb.first;
        int xa = ra.second, xb = rb.second;
        if (pa == pb) return ((xa ^ xb) == w);
        if (sz[pa] < sz[pb]) {
            swap(pa, pb);
            swap(xa, xb);
        }
        // attach pb under pa: need xr[pb] = val[pb] ^ val[pa]
        // val[a] = xa ^ val[pa], val[b] = xb ^ val[pb], and
        // val[a] ^ val[b] = w  =>  val[pa] ^ val[pb] = xa ^ xb ^ w.
        p[pb] = pa;
        xr[pb] = xa ^ xb ^ w;
        sz[pa] += sz[pb];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;
    DSU dsu(N + 1);
    for (int i = 0; i < M; i++) {
        int L, R, X;
        cin >> L >> R >> X;
        if (!dsu.unite(R, L - 1, X)) {
            cout << "No\n";
            return 0;
        }
    }
    vector<int> P(N + 1);
    for (int i = 0; i <= N; i++) P[i] = dsu.find(i).second; // root value 0
    cout << "Yes\n";
    for (int i = 1; i <= N; i++) {
        if (i > 1) cout << ' ';
        cout << (P[i] ^ P[i - 1]);
    }
    cout << '\n';
    return 0;
}
