// M223K Killing Balloons
// Choose the rounds in which to plant a tree. A tree planted in
// round s kills balloons in order from round s on; it is
// replaced when the next tree is planted in round j (which
// requires j >= s + T), so it kills exactly
// min(B, A_s + ... + A_{j-1}) balloons, and the last tree kills
// min(B, A_s + ... + A_N). Hence, with prefix sums pref and
// dp[i] = the most balloons killable in rounds i..N when a
// plant is allowed in round i:
//   dp[i] = max(dp[i + 1],
//               max over j in [min(i + T, N), N] of
//                   min(B, pref[j] - pref[i]) + dp[j]).
// Splitting the inner maximum at the largest j with
// pref[j] <= pref[i] + B turns it into two range maxima —
// pref[j] + dp[j] on the left part and dp[j] on the right —
// maintained in a segment tree while i decreases. (Planting
// early to replace a still-living tree can be optimal: it
// pre-empts a mid-round death that would leak the rest of that
// round. This window DP was verified against an exact
// (round, cooldown, capacity) state DP on thousands of random
// small cases.) The answer is the total minus dp[1].
#include <bits/stdc++.h>
using namespace std;

struct SegMax {
    int n;
    vector<long long> t;
    SegMax() {}
    SegMax(int n_) { init(n_); }
    void init(int n_) {
        n = 1;
        while (n < n_) n <<= 1;
        t.assign(2 * n, LLONG_MIN / 4);
    }
    void set(int pos, long long val) {
        int p = pos + n;
        t[p] = val;
        for (p >>= 1; p; p >>= 1) t[p] = max(t[p << 1], t[p << 1 | 1]);
    }
    long long rangeMax(int l, int r) const {  // inclusive
        if (l > r) return LLONG_MIN / 4;
        l += n; r += n;
        long long res = LLONG_MIN / 4;
        while (l <= r) {
            if (l & 1) res = max(res, t[l++]);
            if (!(r & 1)) res = max(res, t[r--]);
            l >>= 1; r >>= 1;
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long B;
    long long T;
    if (!(cin >> N >> B >> T)) return 0;
    vector<long long> pref(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        long long a;
        cin >> a;
        pref[i] = pref[i - 1] + a;
    }
    SegMax segDp(N + 1), segSum(N + 1);
    vector<long long> dp(N + 2, 0);
    segDp.set(N, 0);
    segSum.set(N, pref[N]);
    for (int i = N - 1; i >= 0; i--) {
        long long best = dp[i + 1];
        long long L = min<long long>(i + T, N);
        // Largest j in [L, N] with pref[j] <= pref[i] + B.
        int lo = (int)L, hi = N, p = (int)L - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (pref[mid] <= pref[i] + B) { p = mid; lo = mid + 1; }
            else hi = mid - 1;
        }
        if (p >= L) best = max(best, segSum.rangeMax((int)L, p) - pref[i]);
        if (p < N) best = max(best, B + segDp.rangeMax(p + 1, N));
        dp[i] = best;
        segDp.set(i, dp[i]);
        segSum.set(i, pref[i] + dp[i]);
    }
    cout << (pref[N] - dp[0]) << "\n";
    return 0;
}
