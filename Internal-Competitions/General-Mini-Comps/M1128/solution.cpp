// M1128 Lucky Bin Packing
// Put N coins into B boxes, each box holding between 1 and K
// coins, such that no box count is a multiple of U and B itself is
// not a multiple of U.  Minimise B, or output -1 if impossible.
// (N, K, U up to 1e9, so this is a closed form, not a DP.)
//
// Let K' be the largest allowed box count (largest c <= K with
// c % U != 0) and S the set of allowed counts.
// - U == 1: every count is a multiple of U -> -1.
// - K' == 1: every box holds exactly 1 coin, so B = N; answer N
//   if N % U != 0, else -1.
// - U == 2: every box holds an odd count and B must be odd, so N
//   must be odd; take the smallest odd B >= ceil(N / K') with
//   B <= N.
// - U >= 3, K' >= 2: for B >= 2 the achievable sums are exactly
//   the interval [B, B*K'] with ONE exception: the sum B*K' - 1
//   (i.e. total reduction 1 from all-maximal boxes) is impossible
//   when K' % U == 1, because the only way to reduce by 1 is a box
//   of K' - 1 coins, which is then a forbidden multiple of U, and
//   no split of 1 exists.  (Verified exhaustively against a DP
//   over achievable sums for all small N, K, U.)  So scan B upward
//   from ceil(N / K') (at most a couple of steps: skip multiples
//   of U and the single exceptional case), requiring B <= N.
//   B == 1 is checked directly: N itself must be an allowed count.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int64 N, K, U;
    if (!(cin >> N >> K >> U)) return 0;
    if (U == 1) { cout << -1 << "\n"; return 0; }
    int64 Kp = (K % U == 0) ? K - 1 : K; // largest allowed count, >= 1 since U >= 2
    if (Kp == 1) {
        cout << (N % U != 0 ? N : -1) << "\n";
        return 0;
    }
    if (U == 2) {
        if (N % 2 == 0) { cout << -1 << "\n"; return 0; }
        int64 B = (N + Kp - 1) / Kp;
        if (B % 2 == 0) B++;
        cout << (B <= N ? B : -1) << "\n";
        return 0;
    }
    // U >= 3, Kp >= 2
    int64 B0 = (N + Kp - 1) / Kp;
    if (B0 == 1) {
        // one box: N must itself be an allowed count, and 1 % U != 0 holds
        if (N <= K && N % U != 0) { cout << 1 << "\n"; return 0; }
        B0 = 2;
    }
    for (int64 B = B0;; B++) {
        if (B > N) { cout << -1 << "\n"; return 0; }
        if (B % U == 0) continue;
        int64 R = B * Kp - N; // total reduction from all-maximal boxes, >= 0
        if (R == 1 && Kp % U == 1) continue; // the single exception
        cout << B << "\n";
        return 0;
    }
}
