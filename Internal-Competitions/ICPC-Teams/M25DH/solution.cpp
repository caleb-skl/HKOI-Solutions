// M25DH Breaking Nine Tiles
// Nine tiles on a circle; start on tile 1. Breaking the current
// tile costs the current X, then X ^= A_i. Moving to an adjacent
// tile costs T. Crucially, the player may pass through BROKEN
// tiles only: stepping onto an unbroken tile breaks it on the spot
// (paying the move and the break). Hence the broken set is always
// an arc containing tile 1, and the player stands at one of its
// ends. The XOR of a broken arc is fixed by the arc, so DP over
// arcs is exact: dp over (left end, length, side stood on), where
// expanding the arc by one tile costs the break price
// X0 ^ xor(arc) plus T times the distance travelled through the
// arc to reach the new tile (1 from the near end, len from the
// far end).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long T, X0;
    if (!(cin >> T >> X0)) return 0;
    vector<long long> A(9);
    for (int i = 0; i < 9; i++) cin >> A[i];
    // doubled array over indices -9..18 for arc XORs
    auto aval = [&](int idx) { return A[((idx % 9) + 9) % 9]; };
    const int OFF = 9, W = 27;
    vector<long long> pref(W + 1, 0);
    for (int i = 0; i < W; i++) pref[i + 1] = pref[i] ^ aval(i - OFF);
    auto arcXor = [&](int a, int len) {  // xor of A over indices a..a+len-1
        return pref[a + OFF + len] ^ pref[a + OFF];
    };
    const long long INF = (long long)4e18;
    // dp[a+8][len][side], a in [-8, 0]
    static long long dp[9][10][2];
    for (int i = 0; i < 9; i++)
        for (int l = 0; l < 10; l++) dp[i][l][0] = dp[i][l][1] = INF;
    dp[8][1][0] = dp[8][1][1] = X0;  // a = 0: tile 1 broken in place
    for (int len = 1; len < 9; len++) {
        for (int ai = 0; ai < 9; ai++) {
            int a = ai - 8;
            if (a > 0 || a + len - 1 < 0) continue;  // arc must contain 0
            for (int side = 0; side < 2; side++) {
                long long cur = dp[ai][len][side];
                if (cur == INF) continue;
                long long breakCost = X0 ^ arcXor(a, len);
                // expand left to a-1: distance 1 from left end, len from right end
                if (ai >= 1) {
                    long long distSteps = (side == 0) ? 1 : len;
                    long long &ref = dp[ai - 1][len + 1][0];
                    ref = min(ref, cur + breakCost + T * distSteps);
                }
                // expand right to a+len: distance 1 from right end, len from left end
                {
                    long long distSteps = (side == 1) ? 1 : len;
                    long long &ref = dp[ai][len + 1][1];
                    ref = min(ref, cur + breakCost + T * distSteps);
                }
            }
        }
    }
    long long ans = INF;
    for (int ai = 0; ai < 9; ai++)
        for (int side = 0; side < 2; side++)
            ans = min(ans, dp[ai][9][side]);
    cout << ans << "\n";
    return 0;
}
