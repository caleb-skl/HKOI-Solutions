// T25G2 Sliding Crates
// Slide from p iff D[p] < min(D[p+1..p+W])  <=>  L[p] - p > W,
// where L[p] = first index > p with D[L[p]] <= D[p] (next less-or-equal).
// So a crate (W, X) stops at the first p >= X with d[p] = L[p]-p <= W,
// or at the last legal position N-W+1 if there is no such p.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> D(N + 2, 0);
    for (int i = 1; i <= N; ++i) cin >> D[i];

    const int INF = N + 5;
    vector<int> d(N + 2, INF);
    vector<int> st;
    st.reserve(N);
    for (int p = N; p >= 1; --p) {
        while (!st.empty() && D[st.back()] > D[p]) st.pop_back();
        int L = st.empty() ? INF : st.back();
        d[p] = (L >= INF ? INF : L - p);
        st.push_back(p);
    }

    // Segment tree over d[1..N] for range-minimum; walk finds the first
    // position in [l, r] whose value <= W.
    int SZ = 1;
    while (SZ < N + 2) SZ <<= 1;
    vector<int> seg(2 * SZ, INF);
    for (int i = 1; i <= N; ++i) seg[SZ + i - 1] = d[i];
    for (int i = SZ - 1; i >= 1; --i) seg[i] = min(seg[2 * i], seg[2 * i + 1]);

    auto range_min = [&](int l, int r) {
        int res = INF;
        int a = SZ + l - 1, b = SZ + r - 1;
        while (a <= b) {
            if (a & 1) res = min(res, seg[a++]);
            if (!(b & 1)) res = min(res, seg[b--]);
            a >>= 1; b >>= 1;
        }
        return res;
    };

    // First index in [l, r] with d[idx] <= W, or -1 if none.
    function<int(int, int, int, int, int, int)> find_first =
        [&](int node, int nl, int nr, int l, int r, int W) -> int {
        if (nr < l || nl > r || seg[node] > W) return -1;
        if (nl == nr) return nl;
        int mid = (nl + nr) >> 1;
        int left = find_first(node << 1, nl, mid, l, r, W);
        if (left != -1) return left;
        return find_first(node << 1 | 1, mid + 1, nr, l, r, W);
    };

    string out;
    out.reserve(M * 4);
    for (int i = 0; i < M; ++i) {
        int W, X;
        cin >> W >> X;
        int last = N - W + 1;              // rightmost legal position
        int ans = last;
        if (X < last) {
            int p = -1;
            if (range_min(X, last) <= W)
                p = find_first(1, 1, SZ, X, last, W);
            if (p != -1) ans = p;
        }
        out += to_string(ans);
        out += '\n';
    }
    cout << out;
    return 0;
}
