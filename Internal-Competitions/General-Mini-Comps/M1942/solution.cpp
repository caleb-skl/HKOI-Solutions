// M1942 Connectedness Calculation
//
// Each edge of K_N is kept independently with probability q = 1 - p/100.
// Find the expected number of connected components of the random graph.
//
// Count components by their vertex sets: for a fixed set S of k vertices,
// S is exactly one component iff G[S] is connected and no edge joins S
// to its complement. Summing over all sets (linearity of expectation),
//
//     E(N, q) = sum_{k=1}^{N} C(N, k) * a_k * (1-q)^{k(N-k)},
//
// where a_k = P(G(k, q) is connected). The a_k follow the classical
// recurrence obtained by looking at the component of vertex 1:
//
//     a_1 = 1,
//     a_k = 1 - sum_{j=1}^{k-1} C(k-1, j-1) * a_j * (1-q)^{j(k-j)}.
//
// Queries are grouped by p (hence by q); for each distinct q the table
// a_1..a_maxN costs O(maxN^3) with maxN <= 50, which is trivial. All
// arithmetic is long double. The degenerate cases fall out of the
// formula: q = 0 gives a_k = 0 for k >= 2 and E = N; q = 1 gives
// a_k = 1 and only the k = N term survives, E = 1 (the factor
// (1-q)^0 with k = N is taken as 1).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    vector<int> N(T), P(T);
    int maxN = 0;
    for (int i = 0; i < T; ++i) {
        cin >> N[i] >> P[i];
        maxN = max(maxN, N[i]);
    }

    // Binomial coefficients C[n][k], 0 <= k <= n <= 50, in long double
    // (they are small integers, represented exactly).
    static long double C[55][55];
    for (int n = 0; n <= maxN; ++n) {
        C[n][0] = C[n][n] = 1.0L;
        for (int k = 1; k < n; ++k) C[n][k] = C[n - 1][k - 1] + C[n - 1][k];
    }
    auto pw = [](long double base, int e) -> long double {
        if (e == 0) return 1.0L;  // includes 0^0 := 1
        return powl(base, (long double)e);
    };

    vector<long double> ans(T);
    map<int, vector<int>> byP;
    for (int i = 0; i < T; ++i) byP[P[i]].push_back(i);

    vector<long double> a(maxN + 1);
    for (const auto& [p, idxs] : byP) {
        long double q = 1.0L - (long double)p / 100.0L;  // edge present
        long double r = 1.0L - q;                        // edge absent
        int mN = 0;
        for (int i : idxs) mN = max(mN, N[i]);

        a[1] = 1.0L;
        for (int k = 2; k <= mN; ++k) {
            long double s = 0.0L;
            for (int j = 1; j < k; ++j)
                s += C[k - 1][j - 1] * a[j] * pw(r, j * (k - j));
            a[k] = 1.0L - s;
        }
        for (int i : idxs) {
            int n = N[i];
            long double E = 0.0L;
            for (int k = 1; k <= n; ++k)
                E += C[n][k] * a[k] * pw(r, k * (n - k));
            ans[i] = E;
        }
    }

    cout.setf(ios::fixed);
    cout << setprecision(10);
    for (int i = 0; i < T; ++i) cout << ans[i] << '\n';
    return 0;
}
