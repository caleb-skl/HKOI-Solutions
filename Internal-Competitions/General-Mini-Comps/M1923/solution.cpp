// M1923 Hypercube Network
//
// Minimum spanning tree of the N-dimensional hypercube: the vertices are
// the 2^N binary strings of length N, and the edge flipping position p
// has weight w[p]. Output the MST weight modulo 1e9+7 (the true minimum
// first, then the modulus). N <= 1000, w[i] <= 1e5.
//
// Run Kruskal's algorithm by dimension. Sort the weights increasingly,
// w_(1) <= w_(2) <= ... <= w_(N), and process dimensions in that order.
// After the k cheapest dimensions have been processed, the connected
// components are exactly the 2^(N-k) subcubes spanned by those
// dimensions. The edges of the next dimension flip one further bit, so
// they pair each component with a distinct other component: they form a
// perfect matching between the 2^(N-k) components. A matching has no
// cycles, so Kruskal takes every one of its 2^(N-k-1) edges, and the
// components become the subcubes of the first k+1 dimensions. Induction
// over k gives the closed form
//
//     MST = sum_{k=0}^{N-1} w_(k+1) * 2^(N-1-k),
//
// evaluated here modulo 1e9+7 with running powers of 2. (The true value
// has up to ~2^1000 in it, so it is never materialised.)
//
// Total complexity O(N log N) for the sort.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    vector<long long> w(N);
    for (int i = 0; i < N; ++i) cin >> w[i];
    sort(w.begin(), w.end());

    const long long MOD = 1000000007LL;
    long long ans = 0;
    long long pow2 = 1;  // 2^(N-1-k) for the current k, starting at k = N-1
    for (int k = N - 1; k >= 0; --k) {
        ans = (ans + (w[k] % MOD) * pow2) % MOD;
        pow2 = (pow2 * 2) % MOD;
    }
    cout << ans << '\n';
    return 0;
}
