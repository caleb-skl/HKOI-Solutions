// M1814 Polynomial Quest
// Find A with A + A covering [0, N].  Construction: for a block size m,
// A = {0, 1, ..., m} u {k m : 2 <= k <= t} with t = ceil((N - m) / m).
// Pairwise sums cover [0, 2m] (small + small) and each [k m, k m + m]
// (multiple + small), which tile [0, (t+1) m] >= [0, N]; every element
// is at most N.  m is chosen to minimise |A| (about 2 sqrt(N)).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    if (N == 0) {
        cout << 1 << "\n0\n";
        return 0;
    }
    long long bestM = 1, bestSize = LLONG_MAX, bestT = 0;
    for (long long m = 1; m * m <= 4 * N + 4 || m <= 2; m++) {
        long long t = (N - m + m - 1) / m; // ceil((N - m) / m), >= 0 for m <= N
        if (t < 0) t = 0;
        long long size = (m + 1) + max(0LL, t - 1);
        if (size < bestSize) { bestSize = size; bestM = m; bestT = t; }
        if (m > 2 * sqrt((long double)N) + 2 && m > N) break;
    }
    // also scan a window around sqrt(N) in case the loop bound cut early
    long long m0 = sqrtl((long double)N);
    for (long long m = max(1LL, m0 - 3); m <= m0 + 3; m++) {
        long long t = (N - m + m - 1) / m;
        if (t < 0) t = 0;
        long long size = (m + 1) + max(0LL, t - 1);
        if (size < bestSize) { bestSize = size; bestM = m; bestT = t; }
    }
    vector<long long> A;
    for (long long v = 0; v <= bestM; v++) A.push_back(v);
    for (long long k = 2; k <= bestT; k++) A.push_back(k * bestM);
    cout << A.size() << "\n";
    for (size_t i = 0; i < A.size(); i++) {
        if (i) cout << ' ';
        cout << A[i];
    }
    cout << "\n";
    return 0;
}
