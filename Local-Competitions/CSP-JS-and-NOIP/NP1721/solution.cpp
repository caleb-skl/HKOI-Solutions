#include <bits/stdc++.h>
using namespace std;

// NP1721: union-find over spheres plus a virtual bottom node
// (n) and top node (n + 1). Spheres touch iff squared centre
// distance <= (2r)^2 — computed in __int128 since coordinates
// reach 1e9 (the squared sum reaches ~1.2e19 > int64 max).

struct DSU {
    vector<int> p;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a != b) p[a] = b;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("cheese.in", "r", stdin)) return 0;
    if (!freopen("cheese.out", "w", stdout)) return 0;
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        long long h, r;
        cin >> n >> h >> r;
        vector<long long> x(n), y(n), z(n);
        for (int i = 0; i < n; i++) cin >> x[i] >> y[i] >> z[i];
        DSU dsu(n + 2);
        __int128 lim = (__int128)4 * r * r;
        for (int i = 0; i < n; i++) {
            if (z[i] - r <= 0) dsu.unite(i, n);
            if (z[i] + r >= h) dsu.unite(i, n + 1);
            for (int j = i + 1; j < n; j++) {
                __int128 dx = x[i] - x[j], dy = y[i] - y[j], dz = z[i] - z[j];
                if (dx * dx + dy * dy + dz * dz <= lim) dsu.unite(i, j);
            }
        }
        cout << (dsu.find(n) == dsu.find(n + 1) ? "Yes\n" : "No\n");
    }
    return 0;
}
