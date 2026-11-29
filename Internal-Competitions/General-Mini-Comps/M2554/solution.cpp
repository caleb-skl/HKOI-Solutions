#include <bits/stdc++.h>
using namespace std;

// M2554 Playing Cards (C++20 function task). For one query [l, r],
// the best score of a chosen subsequence ending exactly at position
// i is
//   dp[i] = max(0, max over j < i of dp[j] + sign(A[i] - A[j])),
// which splits by value: the best dp[j] + 1 over A[j] < A[i], the
// best dp[j] over A[j] = A[i], and the best dp[j] - 1 over
// A[j] > A[i]. A Fenwick tree for prefix maxima, one for suffix
// maxima, and a per-value best array over the compressed values of
// the query range evaluate this in O(log n) per card, so one query
// costs O((r - l + 1) log(r - l + 1)). The answer for the query is
// max dp[i] (choosing nothing scores 0).

struct FenwickMax {
    int n;
    vector<int> bit;
    FenwickMax(int n = 0): n(n), bit(n + 1, INT_MIN / 2) {}
    void update(int idx, int val) { for (; idx <= n; idx += idx & -idx) bit[idx] = max(bit[idx], val); }
    int query(int idx) const { int r = INT_MIN / 2; for (; idx > 0; idx -= idx & -idx) r = max(r, bit[idx]); return r; }
};

static int solve_query(const vector<int> &A, int l, int r) {
    vector<int> vals(A.begin() + l, A.begin() + r + 1);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int V = (int)vals.size();
    FenwickMax pref(V), suff(V);
    vector<int> valBest(V + 1, INT_MIN / 2);
    int best = 0;
    for (int i = l; i <= r; i++) {
        int c = int(lower_bound(vals.begin(), vals.end(), A[i]) - vals.begin()) + 1; // 1-based rank
        int dpi = 0;
        int less = pref.query(c - 1);
        if (less > INT_MIN / 4) dpi = max(dpi, less + 1);
        if (valBest[c] > INT_MIN / 4) dpi = max(dpi, valBest[c]); // equal value: +0
        int greater = suff.query(V - c);
        if (greater > INT_MIN / 4) dpi = max(dpi, greater - 1);
        best = max(best, dpi);
        pref.update(c, dpi);
        suff.update(V - c + 1, dpi);
        valBest[c] = max(valBest[c], dpi);
    }
    return best;
}

vector<int> playing_cards(int N, vector<int> A, int Q, vector<int> L, vector<int> R) {
    vector<int> ans(Q);
    for (int q = 0; q < Q; q++) ans[q] = solve_query(A, L[q], R[q]);
    return ans;
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    vector<int> L(Q), R(Q);
    for (int i = 0; i < Q; i++) cin >> L[i] >> R[i];
    auto ans = playing_cards(N, A, Q, L, R);
    for (int x : ans) cout << x << "\n";
    return 0;
}
#endif
