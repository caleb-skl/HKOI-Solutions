// M1962 Planar Game
// The polyline and the border frame all lie on grid lines, so the drawing
// is a subgraph of the unit-edge grid graph.  For a planar graph,
// F = E - V + C + 1 (Euler), so the bounded faces are E - V + C, where
// V counts only dots touched by an edge and C counts connected components
// among them (isolated dots would add 1 to both V and C and cancel).
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, r;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n); r.assign(n, 0); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long R, C;
    int Q;
    if (!(cin >> R >> C >> Q)) return 0;
    vector<vector<pair<int,int>>> rows(R), cols(C); // unit-edge intervals [lo, hi)
    auto addSeg = [&](int x1, int y1, int x2, int y2) {
        if (y1 == y2) rows[y1].push_back({min(x1, x2), max(x1, x2)});
        else cols[x1].push_back({min(y1, y2), max(y1, y2)});
    };
    for (int i = 0; i < Q; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        addSeg(x1, y1, x2, y2);
    }
    // border frame
    if (C > 1) {
        rows[0].push_back({0, (int)C - 1});
        if (R > 1) rows[R - 1].push_back({0, (int)C - 1});
    }
    if (R > 1) {
        cols[0].push_back({0, (int)R - 1});
        if (C > 1) cols[C - 1].push_back({0, (int)R - 1});
    }
    int n = (int)(R * C);
    DSU dsu(n);
    vector<char> has(n, 0);
    long long E = 0;
    auto id = [&](int x, int y) { return (int)(y * C + x); };
    for (int y = 0; y < R; y++) {
        auto& v = rows[y];
        if (v.empty()) continue;
        sort(v.begin(), v.end());
        int lo = v[0].first, hi = v[0].second;
        auto flush = [&]() {
            for (int x = lo; x < hi; x++) {
                E++;
                has[id(x, y)] = has[id(x + 1, y)] = 1;
                dsu.unite(id(x, y), id(x + 1, y));
            }
        };
        for (size_t i = 1; i < v.size(); i++) {
            if (v[i].first > hi) { flush(); lo = v[i].first; hi = v[i].second; }
            else hi = max(hi, v[i].second);
        }
        flush();
    }
    for (int x = 0; x < C; x++) {
        auto& v = cols[x];
        if (v.empty()) continue;
        sort(v.begin(), v.end());
        int lo = v[0].first, hi = v[0].second;
        auto flush = [&]() {
            for (int y = lo; y < hi; y++) {
                E++;
                has[id(x, y)] = has[id(x, y + 1)] = 1;
                dsu.unite(id(x, y), id(x, y + 1));
            }
        };
        for (size_t i = 1; i < v.size(); i++) {
            if (v[i].first > hi) { flush(); lo = v[i].first; hi = v[i].second; }
            else hi = max(hi, v[i].second);
        }
        flush();
    }
    long long V = 0, comp = 0;
    for (int i = 0; i < n; i++) if (has[i]) {
        V++;
        if (dsu.find(i) == i) comp++;
    }
    cout << (E - V + comp) << "\n";
    return 0;
}
