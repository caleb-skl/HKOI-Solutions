// M1714 Different Subarrays
// For each right end r let g(r) be the largest l such that A[l..r]
// contains at least M distinct values (0 if none).  g is
// non-decreasing: it is computed with two pointers by advancing l
// whenever A[l] can be dropped without the distinct count falling
// below M.  A query (L, R) asks
//   sum_{r=L}^{R} max(0, g(r) - L + 1).
// Process queries offline with L decreasing: stepping L down by 1
// adds +1 to the contribution of every r >= max(L, r0), where r0 is
// the first index with g(r) >= L (a suffix, since g is monotone).
// A Fenwick tree with range add / range sum answers each query in
// O(log N).
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> b1, b2;
    Fenwick(int n = 0) { init(n); }
    void init(int n_) { n = n_; b1.assign(n + 2, 0); b2.assign(n + 2, 0); }
    void add(vector<long long>& b, int i, long long v) {
        for (; i <= n; i += i & -i) b[i] += v;
    }
    long long sumPrefix(const vector<long long>& b, int i) const {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += b[i];
        return s;
    }
    void internalAdd(int i, long long v) {
        add(b1, i, v);
        add(b2, i, v * (i - 1));
    }
    void rangeAdd(int l, int r, long long v) {
        if (l > r) return;
        internalAdd(l, v);
        internalAdd(r + 1, -v);
    }
    long long prefixSum(int i) const {
        return sumPrefix(b1, i) * i - sumPrefix(b2, i);
    }
    long long rangeSum(int l, int r) const {
        if (l > r) return 0;
        return prefixSum(r) - prefixSum(l - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> A(N + 1);
    vector<long long> vals;
    vals.reserve(N);
    for (int i = 1; i <= N; i++) { cin >> A[i]; vals.push_back(A[i]); }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vector<int> a(N + 1);
    for (int i = 1; i <= N; i++)
        a[i] = int(lower_bound(vals.begin(), vals.end(), A[i]) - vals.begin());
    // g(r): largest l with >= M distinct values in A[l..r], else 0
    vector<int> g(N + 2, 0);
    vector<int> freq(vals.size(), 0);
    int distinct = 0, l = 1;
    for (int r = 1; r <= N; r++) {
        if (freq[a[r]]++ == 0) distinct++;
        while (l <= r) {
            int drop = (freq[a[l]] == 1) ? 1 : 0; // distinct lost by removing A[l]
            if (distinct - drop < M) break;
            if (drop) distinct--;
            freq[a[l]]--;
            l++;
        }
        g[r] = (distinct >= M) ? l : 0;
    }
    int K;
    cin >> K;
    struct Q { int L, R, id; };
    vector<Q> byL(K);
    for (int i = 0; i < K; i++) {
        cin >> byL[i].L >> byL[i].R;
        byL[i].id = i;
    }
    vector<long long> ans(K);
    sort(byL.begin(), byL.end(), [](const Q& x, const Q& y) { return x.L > y.L; });
    Fenwick bit(N + 2);
    int r0 = N + 1; // first index with g(index) >= current L
    size_t qi = 0;
    for (int L = N; L >= 1; L--) {
        while (r0 > 1 && g[r0 - 1] >= L) r0--;
        bit.rangeAdd(max(L, r0), N, 1);
        while (qi < byL.size() && byL[qi].L == L) {
            ans[byL[qi].id] = bit.rangeSum(byL[qi].L, byL[qi].R);
            qi++;
        }
    }
    string out;
    for (int i = 0; i < K; i++) {
        out += to_string(ans[i]);
        out += '\n';
    }
    cout << out;
    return 0;
}
