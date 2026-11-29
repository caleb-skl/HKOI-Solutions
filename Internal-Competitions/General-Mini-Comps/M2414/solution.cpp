#include <bits/stdc++.h>
using namespace std;

// M2414 Block Removal. In one operation, the columns in [L, R] that
// lose a block must be pairwise at distance >= K, so any K consecutive
// columns form a clique in the conflict graph of individual blocks
// (blocks in one column also pairwise conflict). That conflict graph
// is a unit interval graph, hence perfect, so the minimum number of
// operations equals the largest clique weight: the maximum, over all
// windows of K consecutive columns inside [L, R], of the sum of A in
// the window (or the sum over [L, R] when the range is shorter than
// K). With S_w = A_w + ... + A_{w+K-1}, a point update of A_x adds V
// to S_w for w in [x-K+1, x]: a lazy segment tree over S supports
// range add / range max in O(log N); a Fenwick tree over A gives the
// short-range sums. Sums use __int128 internally.

struct SegTree {
    int n;
    vector<__int128> mx, lazy;
    SegTree(const vector<__int128> &a) {
        int sz = (int)a.size();
        n = 1;
        while (n < sz) n *= 2;
        mx.assign(2 * n, 0);
        lazy.assign(2 * n, 0);
        for (int i = 0; i < sz; i++) mx[n + i] = a[i];
        for (int i = n - 1; i >= 1; i--) mx[i] = max(mx[2 * i], mx[2 * i + 1]);
    }
    void apply(int v, __int128 val) { mx[v] += val; lazy[v] += val; }
    void push(int v) {
        if (lazy[v] != 0) { apply(2 * v, lazy[v]); apply(2 * v + 1, lazy[v]); lazy[v] = 0; }
    }
    void range_add(int v, int nl, int nr, int l, int r, __int128 val) {
        if (r < nl || nr < l) return;
        if (l <= nl && nr <= r) { apply(v, val); return; }
        push(v);
        int mid = (nl + nr) / 2;
        range_add(2 * v, nl, mid, l, r, val);
        range_add(2 * v + 1, mid + 1, nr, l, r, val);
        mx[v] = max(mx[2 * v], mx[2 * v + 1]);
    }
    void range_add(int l, int r, __int128 val) {
        if (l > r) return;
        range_add(1, 0, n - 1, l, r, val);
    }
    __int128 range_max(int v, int nl, int nr, int l, int r) {
        if (r < nl || nr < l) return -1;
        if (l <= nl && nr <= r) return mx[v];
        push(v);
        int mid = (nl + nr) / 2;
        return max(range_max(2 * v, nl, mid, l, r), range_max(2 * v + 1, mid + 1, nr, l, r));
    }
    __int128 range_max(int l, int r) { return range_max(1, 0, n - 1, l, r); }
};

string toString(__int128 x) {
    if (x == 0) return "0";
    bool neg = x < 0;
    if (neg) x = -x;
    string s;
    while (x > 0) { s.push_back('0' + (int)(x % 10)); x /= 10; }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    long long K;
    if (!(cin >> N >> K >> Q)) return 0;
    vector<__int128> A(N + 2, 0);
    for (int i = 1; i <= N; i++) { long long v; cin >> v; A[i] = v; }
    // Fenwick for range sums of A
    vector<__int128> bit(N + 2, 0);
    auto bit_add = [&](int idx, __int128 val) { for (; idx <= N; idx += idx & -idx) bit[idx] += val; };
    function<__int128(int)> bit_sum = [&](int idx) { __int128 s = 0; for (; idx > 0; idx -= idx & -idx) s += bit[idx]; return s; };
    for (int i = 1; i <= N; i++) bit_add(i, A[i]);
    // window sums S_w for w = 1..N-K+1 (1-based), stored 0-based
    int W = (K <= N) ? (int)(N - K + 1) : 0;
    vector<__int128> S(max(W, 1), 0);
    if (W > 0) {
        __int128 cur = 0;
        for (int i = 1; i <= K; i++) cur += A[i];
        S[0] = cur;
        for (int w = 2; w <= W; w++) { cur += A[w + K - 1] - A[w - 1]; S[w - 1] = cur; }
    }
    SegTree seg(S);
    string out;
    for (int qq = 0; qq < Q; qq++) {
        int T; cin >> T;
        if (T == 1) {
            int L, R; cin >> L >> R;
            __int128 ans;
            if (R - L + 1 < K) ans = bit_sum(R) - bit_sum(L - 1);
            else ans = seg.range_max(L - 1, R - (int)K); // w in [L, R-K+1] -> 0-based [L-1, R-K]
            out += toString(ans) + "\n";
        } else {
            int X; long long V; cin >> X >> V;
            A[X] += V;
            bit_add(X, V);
            if (W > 0) {
                int lo = max(1, (int)(X - K + 1));
                int hi = min(X, W);
                seg.range_add(lo - 1, hi - 1, V);
            }
        }
    }
    cout << out;
    return 0;
}
