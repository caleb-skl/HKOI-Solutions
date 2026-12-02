// M0822 Diamond Chain II
// Maximum sum of two non-overlapping non-empty contiguous
// chains; removing everything (sum 0) is allowed, so the answer
// is floored at 0.  Any two disjoint subarrays are separated by
// some split point, so: best subarray sum on each side of every
// split (Kadane from the left and from the right), maximise the
// sum over splits.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> v(N);
    for (int i = 0; i < N; i++) cin >> v[i];
    if (N < 2) {
        cout << 0 << "\n";
        return 0;
    }
    vector<long long> L(N), R(N);
    long long cur = v[0], best = v[0];
    L[0] = best;
    for (int i = 1; i < N; i++) {
        cur = max(v[i], cur + v[i]);
        best = max(best, cur);
        L[i] = best;
    }
    cur = v[N - 1]; best = v[N - 1];
    R[N - 1] = best;
    for (int i = N - 2; i >= 0; i--) {
        cur = max(v[i], cur + v[i]);
        best = max(best, cur);
        R[i] = best;
    }
    long long ans = 0;
    for (int i = 0; i + 1 < N; i++) ans = max(ans, L[i] + R[i + 1]);
    cout << ans << "\n";
    return 0;
}
