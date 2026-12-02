#include <bits/stdc++.h>
using namespace std;

// Segment tree with lazy range add, range values = slack per coordinate.
struct SegTree {
    int n;
    vector<int> mn, lz;
    SegTree() {}
    SegTree(const vector<int>& a) { build(a); }
    void build(const vector<int>& a) {
        n = (int)a.size();
        mn.assign(4 * n, 0);
        lz.assign(4 * n, 0);
        build(1, 0, n - 1, a);
    }
    void build(int v, int l, int r, const vector<int>& a) {
        if (l == r) { mn[v] = a[l]; return; }
        int m = (l + r) / 2;
        build(2 * v, l, m, a);
        build(2 * v + 1, m + 1, r, a);
        mn[v] = min(mn[2 * v], mn[2 * v + 1]);
    }
    void push(int v) {
        if (lz[v]) {
            for (int u : {2 * v, 2 * v + 1}) { mn[u] += lz[v]; lz[u] += lz[v]; }
            lz[v] = 0;
        }
    }
    void add(int v, int l, int r, int ql, int qr, int delta) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { mn[v] += delta; lz[v] += delta; return; }
        push(v);
        int m = (l + r) / 2;
        add(2 * v, l, m, ql, qr, delta);
        add(2 * v + 1, m + 1, r, ql, qr, delta);
        mn[v] = min(mn[2 * v], mn[2 * v + 1]);
    }
    void add(int l, int r, int delta) { if (l <= r) add(1, 0, n - 1, l, r, delta); }
    // first index >= L with value < need; returns n if none
    int firstBelow(int v, int l, int r, int L, int need) {
        if (r < L || mn[v] >= need) return n;
        if (l == r) return l;
        push(v);
        int m = (l + r) / 2;
        int left = firstBelow(2 * v, l, m, L, need);
        if (left != n) return left;
        return firstBelow(2 * v + 1, m + 1, r, L, need);
    }
    int firstBelow(int L, int need) { return firstBelow(1, 0, n - 1, L, need); }
};

struct BIT {
    int n;
    vector<int> bit;
    BIT(int n = 0) : n(n), bit(n + 1, 0) {}
    void add(int idx, int delta) { for (int i = idx + 1; i <= n; i += i & -i) bit[i] += delta; }
    int sumPrefix(int idx) const { int s = 0; for (int i = idx + 1; i > 0; i -= i & -i) s += bit[i]; return s; }
    // smallest idx with sumPrefix(idx) >= k (k >= 1)
    int kth(int k) const {
        int idx = 0;
        int pw = 1;
        while ((pw << 1) <= n) pw <<= 1;
        for (int step = pw; step; step >>= 1) {
            int nxt = idx + step;
            if (nxt <= n && bit[nxt] < k) { k -= bit[nxt]; idx = nxt; }
        }
        return idx; // 0-based coordinate = idx (since internal index idx+1 > position)
    }
};

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static size_t ipos = 0, ilen = 0;
inline int fastInt() {
    int x = 0;
    int c;
    do {
        if (ipos >= ilen) { ilen = fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (!ilen) return 0; }
        c = ibuf[ipos++];
    } while (c < '0' || c > '9');
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (!ilen) return x; }
        c = ibuf[ipos++];
    }
    return x;
}

int main() {
    int N = fastInt();
    if (!N) return 0;
    vector<int> V(N + 1);
    for (int j = 1; j <= N; j++) V[j] = fastInt();
    vector<int> P(N + 1);
    for (int i = 1; i <= N; i++) P[i] = fastInt();
    // subtree sizes (parents have smaller indices)
    vector<int> sz(N + 1, 1);
    for (int i = N; i >= 1; i--) if (P[i] >= 1) sz[P[i]] += sz[i];
    // coordinate compression: values of V plus 0
    vector<int> coords(V.begin() + 1, V.end());
    coords.push_back(0);
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());
    int M = coords.size();
    auto posOf = [&](int v) { return (int)(lower_bound(coords.begin(), coords.end(), v) - coords.begin()); };
    vector<int> pool(M, 0);
    for (int j = 1; j <= N; j++) pool[posOf(V[j])]++;
    // slack(c) = #{pool values > coords[c]}
    vector<int> slack(M, 0);
    int suffix = 0;
    for (int c = M - 1; c >= 0; c--) { slack[c] = suffix; suffix += pool[c]; }
    SegTree st(slack);
    // DSU "previous coordinate with pool > 0" (path-compressed)
    vector<int> dsu(M);
    for (int c = 0; c < M; c++) dsu[c] = pool[c] > 0 ? c : c - 1;
    function<int(int)> findPrev = [&](int x) {
        int root = x;
        while (root >= 0 && dsu[root] != root) root = dsu[root];
        while (x >= 0 && dsu[x] != root) { int nxt = dsu[x]; dsu[x] = root; x = nxt; }
        return root;
    };
    vector<int> R(N + 1, 0), Rpos(N + 1, 0);
    int zeroPos = posOf(0);
    for (int i = 1; i <= N; i++) {
        int l = (P[i] == 0 ? zeroPos : Rpos[P[i]]);
        int need = (sz[i] - 1) + 1; // D_i + 1
        int b = st.firstBelow(l, need); // first index >= l with slack < need (M if none)
        int rMax = min(b, M - 1);
        int r = findPrev(rMax); // largest coordinate <= rMax with pool > 0; >= l by invariant
        R[i] = coords[r];
        Rpos[i] = r;
        if (--pool[r] == 0) dsu[r] = findPrev(r - 1);
        st.add(l, r - 1, -need); // slack on [p, v) decreases by D_i + 1
    }
    string out;
    out.reserve((size_t)N * 4);
    char numbuf[16];
    for (int i = 1; i <= N; i++) {
        if (i > 1) out.push_back(' ');
        int v = R[i], len = 0;
        do { numbuf[len++] = char('0' + v % 10); v /= 10; } while (v);
        while (len) out.push_back(numbuf[--len]);
    }
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
