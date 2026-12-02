#include <bits/stdc++.h>
using namespace std;

// NP1312: by the rearrangement inequality the distance is
// minimised exactly when the two columns pair equal ranks
// (k-th smallest with k-th smallest). If A_seq and B_seq
// are the two columns written as rank sequences, reaching a
// common rank sequence sigma costs d(A_seq, sigma) +
// d(B_seq, sigma) adjacent swaps, where d is the Kendall
// tau distance; by the triangle inequality the minimum over
// sigma is d(A_seq, B_seq) itself, attained at an endpoint.
// That distance is the inversion count of A_seq with each
// element replaced by its position in B_seq. Counted with
// a Fenwick tree; answer taken mod 99,999,997.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("match.in", "r", stdin)) return 0;
    if (!freopen("match.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];
    vector<int> ra(n), rb(n);
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int x, int y) { return a[x] < a[y]; });
    for (int r = 0; r < n; r++) ra[idx[r]] = r;
    sort(idx.begin(), idx.end(), [&](int x, int y) { return b[x] < b[y]; });
    for (int r = 0; r < n; r++) rb[idx[r]] = r;
    vector<int> posInB(n);
    for (int i = 0; i < n; i++) posInB[rb[i]] = i;
    // inversions of S_i = posInB[ra_i]
    vector<int> bit(n + 1, 0);
    auto add = [&](int i, int v) { for (i++; i <= n; i += i & -i) bit[i] += v; };
    auto sum = [&](int i) { long long s = 0; for (i++; i > 0; i -= i & -i) s += bit[i]; return s; };
    long long inv = 0;
    for (int i = 0; i < n; i++) {
        int s = posInB[ra[i]];
        inv += i - sum(s);
        add(s, 1);
    }
    cout << inv % 99999997LL << "\n";
    return 0;
}
