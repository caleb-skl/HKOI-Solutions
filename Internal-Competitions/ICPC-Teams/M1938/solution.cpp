// M1938 Stolen Cards
// The k-th remaining card is the smallest x such that
// x - #{stolen <= x} = k. With the stolen numbers sorted, for
// each query binary-search the number t of stolen cards below
// the answer: the answer is k + t where t = #{stolen < k + t},
// found by binary search over t in [0, M] using upper_bound.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    int M, Q;
    if (!(cin >> N >> M >> Q)) return 0;
    vector<long long> a(M);
    for (int i = 0; i < M; i++) cin >> a[i];
    sort(a.begin(), a.end());
    for (int i = 0; i < Q; i++) {
        long long k;
        cin >> k;
        long long lo = 0, hi = M;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            // number of stolen cards <= k + mid
            long long cnt = upper_bound(a.begin(), a.end(), k + mid) - a.begin();
            if (cnt <= mid) hi = mid;
            else lo = mid + 1;
        }
        long long ans = k + lo;
        cout << ans << (i + 1 == Q ? '\n' : ' ');
    }
    return 0;
}
