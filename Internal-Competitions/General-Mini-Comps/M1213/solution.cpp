// M1213 Magician
// Each wall is a horizontal segment: it lies in some row and spans
// columns x..y inclusive.  The magician passes through a chosen
// column and can pass at most K walls, so before the show some
// walls are removed such that every column is covered by at most K
// remaining walls.  Minimise the number of removed walls --
// equivalently keep as many walls as possible with covering depth
// at most K at every column.
//
// Greedy by right endpoint (classic bounded-depth interval
// scheduling): sort walls by y (then x); keep a wall iff adding it
// keeps the depth <= K on its whole span, otherwise remove it.
// Depths are maintained with a lazy segment tree over compressed
// coordinates (all x_i and y_i + 1), supporting range add and range
// maximum query.  N <= 300,000.
#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> mx, lz;
    SegTree(int n = 0) { init(n); }
    void init(int n_) { n = n_; mx.assign(4 * max(1, n), 0); lz.assign(4 * max(1, n), 0); }
    void push(int node) {
        if (lz[node]) {
            for (int ch : {node << 1, node << 1 | 1}) {
                mx[ch] += lz[node];
                lz[ch] += lz[node];
            }
            lz[node] = 0;
        }
    }
    void add(int node, int l, int r, int ql, int qr, int v) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { mx[node] += v; lz[node] += v; return; }
        push(node);
        int mid = (l + r) / 2;
        add(node << 1, l, mid, ql, qr, v);
        add(node << 1 | 1, mid + 1, r, ql, qr, v);
        mx[node] = max(mx[node << 1], mx[node << 1 | 1]);
    }
    void add(int l, int r, int v) { if (l <= r) add(1, 0, n - 1, l, r, v); }
    int query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return mx[node];
        push(node);
        int mid = (l + r) / 2;
        return max(query(node << 1, l, mid, ql, qr),
                   query(node << 1 | 1, mid + 1, r, ql, qr));
    }
    int query(int l, int r) { return (l <= r) ? query(1, 0, n - 1, l, r) : 0; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long R, C;
    int N;
    long long K;
    if (!(cin >> R >> C >> N >> K)) return 0;
    struct Wall { long long x, y; };
    vector<Wall> walls;
    walls.reserve(N);
    vector<long long> coords;
    coords.reserve(2LL * N);
    for (int i = 0; i < N; i++) {
        long long r, x, y;
        cin >> r >> x >> y;
        walls.push_back({x, y});
        coords.push_back(x);
        coords.push_back(y + 1);
    }
    sort(walls.begin(), walls.end(), [](const Wall& a, const Wall& b) {
        if (a.y != b.y) return a.y < b.y;
        return a.x < b.x;
    });
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());
    // elementary segment s covers columns [coords[s], coords[s+1])
    int S = (int)coords.size() - 1;
    SegTree st(max(1, S));
    long long removed = 0;
    for (auto& w : walls) {
        int li = lower_bound(coords.begin(), coords.end(), w.x) - coords.begin();
        int ri = lower_bound(coords.begin(), coords.end(), w.y + 1) - coords.begin() - 1;
        if (st.query(li, ri) + 1 <= K) {
            st.add(li, ri, 1);
        } else {
            removed++;
        }
    }
    cout << removed << "\n";
    return 0;
}
