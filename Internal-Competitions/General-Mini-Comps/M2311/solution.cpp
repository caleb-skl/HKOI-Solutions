#include <bits/stdc++.h>
using namespace std;

// M2311 Vermilion CD. For each query (L, R), count the subarrays
// inside A[L..R] whose gcd is at most K. Sweep the right endpoint
// r from 1 to N. The gcds of subarrays ending at r take only
// O(log Amax) distinct values, constant on intervals of the left
// endpoint l. For every such interval whose gcd is at most K, add
// 1 to a Fenwick tree (range add, range sum) at those l; then a
// query (L, R) is answered by the range sum over l in [L, R] once
// r reaches R, which counts exactly the subarrays with left end
// at least L, right end at most R and gcd at most K.

struct BIT {
    int n;
    vector<long long> b;
    BIT(int n = 0): n(n), b(n + 2, 0) {}
    void add(int i, long long v) { for (; i <= n; i += i & -i) b[i] += v; }
    long long sumPrefix(int i) const { long long s = 0; for (; i > 0; i -= i & -i) s += b[i]; return s; }
};
// range add, range sum via two BITs
struct RangeBIT {
    BIT b1, b2;
    RangeBIT(int n = 0): b1(n), b2(n) {}
    void rangeAdd(int l, int r, long long v) {
        internalAdd(l, v);
        internalAdd(r + 1, -v);
    }
    void internalAdd(int i, long long v) {
        b1.add(i, v);
        b2.add(i, v * (i - 1));
    }
    long long prefixSum(int i) const { return b1.sumPrefix(i) * i - b2.sumPrefix(i); }
    long long rangeSum(int l, int r) const { return prefixSum(r) - prefixSum(l - 1); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> A(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];
    int Q; cin >> Q;
    vector<vector<pair<int,int>>> queriesAt(N + 1);
    for (int i = 0; i < Q; i++) {
        int L, R; cin >> L >> R;
        queriesAt[R].push_back({L, i});
    }
    vector<long long> ans(Q);
    RangeBIT bit(N + 2);
    // segments of constant gcd for subarrays ending at r:
    // (gcd value, leftmost l, rightmost l), l decreasing order merged
    vector<tuple<long long,int,int>> segs, nxt;
    for (int r = 1; r <= N; r++) {
        nxt.clear();
        nxt.push_back({A[r], r, r});
        for (auto &sg : segs) {
            long long g = std::gcd(get<0>(sg), A[r]);
            if (g == get<0>(nxt.back())) {
                get<1>(nxt.back()) = get<1>(sg);
            } else {
                nxt.push_back({g, get<1>(sg), get<2>(sg)});
            }
        }
        segs.swap(nxt);
        for (auto &sg : segs) {
            if (get<0>(sg) <= K) bit.rangeAdd(get<1>(sg), get<2>(sg), 1);
        }
        for (auto &[L, qi] : queriesAt[r]) ans[qi] = bit.rangeSum(L, r);
    }
    for (int i = 0; i < Q; i++) cout << ans[i] << "\n";
    return 0;
}
