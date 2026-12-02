// M2105 Social Distancing and Compulsory Testing
// The K-th largest subarray average.  Binary search the
// value X: the number of subarrays with average >= X is
// the number of pairs i < j with S_j >= S_i for prefix
// sums S of (P_i - X), counted in O(N log N) by coordinate
// compression and a Fenwick tree.  The count is monotone
// non-increasing in X; find the threshold where it
// crosses K.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K;
    if (!(cin >> N >> K)) return 0;
    vector<double> P(N + 1);
    for (int i = 1; i <= N; i++) { long long v; cin >> v; P[i] = (double)v; }
    vector<double> S(N + 1), vals(N + 1);
    vector<int> bit(N + 2);
    auto countGE = [&](double X) -> long long {
        S[0] = 0;
        for (int i = 1; i <= N; i++) S[i] = S[i - 1] + P[i] - X;
        vals = S;
        sort(vals.begin(), vals.end());
        fill(bit.begin(), bit.end(), 0);
        long long cnt = 0;
        for (int j = 0; j <= N; j++) {
            int rank = (int)(lower_bound(vals.begin(), vals.end(), S[j]) - vals.begin()) + 1;
            for (int q = rank; q > 0; q -= q & -q) cnt += bit[q];
            for (int q = rank; q <= N + 1; q += q & -q) bit[q] += 1;
        }
        return cnt;
    };
    double lo = 0.0, hi = 1e9;
    for (int it = 0; it < 60; it++) {
        double mid = (lo + hi) / 2;
        if (countGE(mid) >= K) lo = mid;
        else hi = mid;
    }
    cout << fixed << setprecision(10) << lo << "\n";
    return 0;
}
