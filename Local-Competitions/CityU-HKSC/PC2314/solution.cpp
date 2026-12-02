#include <bits/stdc++.h>
using namespace std;

// PC2314: sum of Collatz stopping times f(1) + ... + f(N).
// f(2^k * m) = k + f(m) for odd m, so only odd values need
// memoising. For each odd m in increasing order, walk
// Syracuse hops v -> (3v + 1) / 2^{v2(3v + 1)} (each hop
// accounts for 1 + v2(3v + 1) ordinary Collatz steps)
// until reaching 1 or an odd value whose f is already
// known, then unwind the recorded path, storing f for
// the values that are <= N. Trajectory values above N
// are walked through but not stored. The memo is indexed
// by (m - 1) / 2 over odd values <= N; stopping times
// below 1e9 stay around 1132, well inside int range.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    long long oddCount = (N + 1) / 2;
    vector<int> memo(oddCount, -1);
    memo[0] = 0;  // f(1) = 0
    vector<long long> pv;  // pre-hop odd values
    vector<long long> ph;  // hop step counts
    long long total = 0;
    for (long long i = 1; i <= N; i++) {
        long long m = i;
        int twos = __builtin_ctzll((unsigned long long)m);
        m >>= twos;
        long long idx = (m - 1) / 2;
        if (memo[idx] < 0) {
            pv.clear();
            ph.clear();
            long long v = m;
            long long base = 0;
            while (true) {
                if (v == 1) { base = 0; break; }
                if (v <= N && memo[(v - 1) / 2] >= 0) { base = memo[(v - 1) / 2]; break; }
                long long w = 3 * v + 1;
                int k = __builtin_ctzll((unsigned long long)w);
                pv.push_back(v);
                ph.push_back(1 + k);
                v = w >> k;
            }
            long long cur = base;
            for (int t = (int)pv.size() - 1; t >= 0; t--) {
                cur += ph[t];
                long long val = pv[t];
                if (val <= N) memo[(val - 1) / 2] = (int)cur;
            }
        }
        total += (long long)memo[idx] + twos;
    }
    cout << total << "\n";
    return 0;
}
