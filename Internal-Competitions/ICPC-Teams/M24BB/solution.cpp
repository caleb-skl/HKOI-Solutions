// M24BB Brilliant Mathematician
// Maximise (sum of chosen A_i) / (sum of chosen B_i) over subsets
// of exactly K elements. Standard fractional optimisation: for a
// candidate ratio lam, a K-subset with ratio >= lam exists iff
// the sum of the K largest values of (A_i - lam * B_i) is >= 0.
// That check is monotone in lam, so binary search the maximum.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<double> A(N), B(N);
    for (int i = 0; i < N; i++) {
        long long a, b; cin >> a >> b;
        A[i] = (double)a; B[i] = (double)b;
    }
    vector<double> v(N);
    auto feasible = [&](double lam) {
        for (int i = 0; i < N; i++) v[i] = A[i] - lam * B[i];
        nth_element(v.begin(), v.begin() + (N - K), v.end());
        // sum of K largest: elements after position N-K (nth_element
        // puts the (N-K)-th smallest at its place; take the top K)
        double s = 0;
        // nth_element with begin()+(N-K) guarantees elements from
        // N-K onward are >= the pivot; but the top K are exactly
        // those N-K..N-1 only when K = N - (N-K); yes: count = K.
        for (int i = N - K; i < N; i++) s += v[i];
        return s >= 0;
    };
    double lo = 0.0, hi = 1e9;  // answer in [0, 1e9]
    for (int it = 0; it < 80; it++) {
        double mid = (lo + hi) / 2;
        if (feasible(mid)) lo = mid; else hi = mid;
    }
    cout << setprecision(12) << fixed << lo << "\n";
    return 0;
}
