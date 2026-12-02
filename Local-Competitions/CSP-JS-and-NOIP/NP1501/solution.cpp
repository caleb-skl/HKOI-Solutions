#include <bits/stdc++.h>
using namespace std;

// NP1501: blocks of N days paying N coins each. Find the
// largest N with N(N+1)/2 <= K; the full blocks pay
// 1^2 + ... + N^2 and the remaining days pay N+1 each.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("coin.in", "r", stdin)) return 0;
    if (!freopen("coin.out", "w", stdout)) return 0;
    long long K;
    if (!(cin >> K)) return 0;
    long long N = 0;
    while ((N + 1) * (N + 2) / 2 <= K) N++;
    long long ans = N * (N + 1) * (2 * N + 1) / 6;
    ans += (K - N * (N + 1) / 2) * (N + 1);
    cout << ans << "\n";
    return 0;
}
