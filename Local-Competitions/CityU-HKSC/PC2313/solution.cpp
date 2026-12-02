#include <bits/stdc++.h>
using namespace std;

// PC2313: the plane P is the N x M grid A tiled infinitely.
// With S the 2D prefix sums of A, define F(X, Y) = sum of
// P over rows 1..X, columns 1..Y. Writing X = qx N + rx
// and Y = qy M + ry,
//   F = qx qy S(N, M) + qx S(N, ry) + qy S(rx, M) + S(rx, ry)
// (full tiles, full-row strips, full-column strips, and
// the corner), all modulo 1e9+7 with __int128 products.
// The answer is the inclusion-exclusion over the query
// rectangle.

const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<long long>> S(N + 1, vector<long long>(M + 1, 0));
    for (int i = 1; i <= N; i++) {
        long long rowSum = 0;
        for (int j = 1; j <= M; j++) {
            long long a;
            cin >> a;
            rowSum = (rowSum + a) % MOD;
            S[i][j] = (S[i - 1][j] + rowSum) % MOD;
        }
    }
    long long x1, x2, y1, y2;
    cin >> x1 >> x2 >> y1 >> y2;
    auto F = [&](long long X, long long Y) -> long long {
        if (X <= 0 || Y <= 0) return 0;
        long long qx = X / N, rx = X % N;
        long long qy = Y / M, ry = Y % M;
        __int128 res = 0;
        res += (__int128)(qx % MOD) * (qy % MOD) % MOD * S[N][M];
        res += (__int128)(qx % MOD) * S[N][ry];
        res += (__int128)(qy % MOD) * S[rx][M];
        res += S[rx][ry];
        return (long long)(res % MOD);
    };
    long long ans = (F(x2, y2) - F(x1 - 1, y2) - F(x2, y1 - 1) + F(x1 - 1, y1 - 1)) % MOD;
    if (ans < 0) ans += MOD;
    cout << ans << "\n";
    return 0;
}
