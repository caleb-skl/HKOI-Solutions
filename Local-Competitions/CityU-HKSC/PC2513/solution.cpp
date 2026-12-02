#include <bits/stdc++.h>
using namespace std;

// PC2513: for each budget X, try every affordable trap
// level t (cost 2^(t-1); since X <= 1e18 only t <= 60 can
// ever be afforded) and pair it with the best affordable
// protection level, found by binary search in the strictly
// increasing A array (level 0 costs 0). Maximise p * t.
// Q <= 5e5 queries at ~61 binary searches each is fast
// enough in practice.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    long long tmax = min<long long>(K, 60);
    vector<long long> tc(tmax + 1, 0);  // tc[0] = 0 (no trap)
    for (long long t = 1; t <= tmax; t++) tc[t] = 1LL << (t - 1);
    int Q;
    cin >> Q;
    while (Q--) {
        long long X;
        cin >> X;
        long long best = 0;
        for (long long t = 0; t <= tmax && tc[t] <= X; t++) {
            long long rem = X - tc[t];
            long long p = upper_bound(A.begin(), A.end(), rem) - A.begin();  // levels 1..p affordable -> level p
            best = max(best, p * t);
        }
        cout << best << "\n";
    }
    return 0;
}
