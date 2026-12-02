// PL23E - Enthusiast of Algorithms
// The largest M such that sum_i floor(a_i / M) >= K: the predicate
// is monotone decreasing in M, so binary search the boundary,
// capping the sum at K to avoid overflow and allow early exit.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> a(N);
    long long mx = 0;
    for (int i = 0; i < N; i++) {
        cin >> a[i];
        mx = max(mx, a[i]);
    }
    auto feasible = [&](long long M) {
        __int128 s = 0;
        for (long long x : a) {
            s += x / M;
            if (s >= K) return true;
        }
        return s >= K;
    };
    long long lo = 1, hi = mx; // M = 1 is always feasible (sum a_i >= K)
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (feasible(mid)) lo = mid;
        else hi = mid - 1;
    }
    cout << lo << "\n";
    return 0;
}
