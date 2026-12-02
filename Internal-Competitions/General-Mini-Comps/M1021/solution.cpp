// M1021 Elgnatcer
// Count tilings of a 2xN board with 1x2, 2x1 and 2x2 tiles, up to
// 180-degree rotation, modulo 2011.
// Raw tilings: f(0) = 1, f(1) = 1, f(n) = f(n-1) + 2 f(n-2)
// (leftmost column: a vertical domino; or a 2x2 square; or a pair
// of horizontal dominoes).
// Rotation-invariant tilings g(n): fill the two end columns
// together -- vertical dominoes at both ends leave g(n-2); a 2x2
// square or a horizontal pair at both ends leave g(n-4) -- with
// g(0) = 1, g(1) = 1, g(2) = 3, g(3) = 1 counted directly.
// Burnside: answer = (f(N) + g(N)) / 2.  The division is exact in
// the integers, so f and g are computed modulo 2 * 2011 = 4022
// (the sum is necessarily even, and its residue mod 4022 is even),
// halved, then reduced mod 2011.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    const long long MOD2 = 4022;
    vector<long long> f(N + 1, 0), g(N + 1, 0);
    f[0] = 1;
    if (N >= 1) f[1] = 1;
    for (long long i = 2; i <= N; i++) f[i] = (f[i - 1] + 2 * f[i - 2]) % MOD2;
    g[0] = 1;
    if (N >= 1) g[1] = 1;
    if (N >= 2) g[2] = 3;
    if (N >= 3) g[3] = 1;
    for (long long i = 4; i <= N; i++) g[i] = (g[i - 2] + 2 * g[i - 4]) % MOD2;
    long long S = (f[N] + g[N]) % MOD2;
    cout << (S / 2) % 2011 << "\n";
    return 0;
}
