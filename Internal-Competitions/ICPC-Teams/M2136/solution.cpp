// M2136 Guardian
// Fight the N <= 16 witches in some order. The first witch x
// costs S_x % M; witch x fought in position j >= 2 right after
// witch y costs (j * S_x * E_y) % M. Held-Karp DP over subsets:
// dp[mask][last] = minimum total energy for fighting exactly
// the witches in mask, with `last` fought most recently (in
// position |mask|). The product j * S_x * E_y can reach
// 16 * 1e9 * 1e9 > 2^63, so it is computed in __int128.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> S(N), E(N);
    for (int i = 0; i < N; i++) cin >> S[i] >> E[i];
    int SZ = 1 << N;
    const long long INF = (1LL << 62);
    vector<long long> dp((size_t)SZ * N, INF);
    auto at = [&](int mask, int last) -> long long& { return dp[(size_t)mask * N + last]; };
    for (int x = 0; x < N; x++) at(1 << x, x) = S[x] % M;
    for (int mask = 1; mask < SZ; mask++) {
        int j = __builtin_popcount((unsigned)mask) + 1;  // position of the next witch
        if (j > N) continue;
        for (int last = 0; last < N; last++) {
            long long cur = at(mask, last);
            if (cur == INF) continue;
            for (int x = 0; x < N; x++) {
                if (mask & (1 << x)) continue;
                long long add = (long long)((__int128)j * S[x] * E[last] % M);
                long long& ref = at(mask | (1 << x), x);
                ref = min(ref, cur + add);
            }
        }
    }
    long long ans = INF;
    for (int last = 0; last < N; last++) ans = min(ans, at(SZ - 1, last));
    cout << ans << "\n";
    return 0;
}
