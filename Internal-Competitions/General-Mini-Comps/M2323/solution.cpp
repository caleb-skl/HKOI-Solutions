// M2323 A+B or A-B?
//
// Count pairs (A, B) with L <= B <= A <= R such that
// (A+B) | (A-B) == (A+B), i.e. every 1-bit of A-B is also a 1-bit
// of A+B: (A-B) & ~(A+B) == 0.
//
// Bit DP from the least significant bit. Let c be the carry of
// A+B and t the borrow of A-B at the current bit (a, b the bits
// of A, B; s, d the bits of A+B, A-B). The condition d = 1 => s = 1
// gives, case by case:
//   a == b == v: d = t and s = c, so t = 1 forces c = 1;
//                next state c' = v, t' = t.
//   a != b:      d = 1 - t and s = 1 ^ c, so t = 0 forces c = 0;
//                next state c' = c, t' = b.
// The two range conditions are also checked bit by bit with
// borrows: p = borrow of R - A (A <= R iff it ends at 0) and
// q = borrow of B - L (B >= L iff it ends at 0). The DP state is
// (c, t, p, q) over bits 0..31; a state is accepting iff
// t = p = q = 0 (c is free). Counts fit in 64 bits: at most
// (2*10^9)^2 / 2 < 2^63 pairs.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long L, R;
    if (!(cin >> L >> R)) return 0;

    long long dp[2][2][2][2] = {};
    long long ndp[2][2][2][2] = {};
    dp[0][0][0][0] = 1;
    for (int i = 0; i < 32; i++) {
        memset(ndp, 0, sizeof(ndp));
        int ri = (R >> i) & 1LL;
        int li = (L >> i) & 1LL;
        for (int c = 0; c < 2; c++)
        for (int t = 0; t < 2; t++)
        for (int p = 0; p < 2; p++)
        for (int q = 0; q < 2; q++) {
            long long cur = dp[c][t][p][q];
            if (!cur) continue;
            for (int a = 0; a < 2; a++)
            for (int b = 0; b < 2; b++) {
                int c2, t2;
                if (a == b) {
                    if (t == 1 && c == 0) continue;  // d = 1 but s = 0
                    c2 = a;
                    t2 = t;
                } else {
                    if (t == 0 && c == 1) continue;  // d = 1 but s = 0
                    c2 = c;
                    t2 = b;
                }
                int p2 = (a + p > ri) ? 1 : 0;  // borrow of R - A
                int q2 = (li + q > b) ? 1 : 0;  // borrow of B - L
                ndp[c2][t2][p2][q2] += cur;
            }
        }
        memcpy(dp, ndp, sizeof(dp));
    }
    long long ans = dp[0][0][0][0] + dp[1][0][0][0];
    cout << ans << "\n";
    return 0;
}
