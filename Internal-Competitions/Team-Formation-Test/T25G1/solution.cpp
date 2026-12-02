// T25G1 Linear Zoo (Variant B: EGOI Zoo / record recovery)
// DP over positions. For each prefix length i and each (s, l) = (#snakes,
// #lions) keep a bitset of achievable #parrots p. All layers are kept
// (~43 MB for N = 200) so a witness assignment can be reconstructed
// backwards. Finally pick any (s, l, p) with s >= l >= p.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;
    string T;
    cin >> T;
    // allowed[i]: bitmask over letters 0=S, 1=L, 2=P, 3=N(empty)
    vector<int> allowed(N, 0);
    for (int i = 0; i < N; i++) {
        if (T[i] == '?') allowed[i] = 0b1111;
        else if (T[i] == 'S') allowed[i] = 0b0001;
        else if (T[i] == 'L') allowed[i] = 0b0010;
        else if (T[i] == 'P') allowed[i] = 0b0100;
        else allowed[i] = 0b1000; // 'N'
    }
    for (int j = 0; j < M; j++) {
        int X; char Y;
        cin >> X >> Y;
        --X;
        int bit = (Y == 'S' ? 0b0001 : Y == 'L' ? 0b0010 : 0b0100);
        allowed[X] &= ~bit; // report: area X has NO animal of type Y
    }

    const int W = (N + 64) / 64; // 64-bit words per parrot bitset
    // Layer i holds (s, l) pairs with s + l <= i.
    auto pairCount = [&](int i) { return (i + 1) * (i + 2) / 2; };
    auto pairIdx = [&](int i, int s, int l) {
        return s * (i + 1) - s * (s - 1) / 2 + l;
    };
    vector<vector<unsigned long long>> dp(N + 1);
    for (int i = 0; i <= N; i++)
        dp[i].assign((size_t)pairCount(i) * W, 0ULL);
    dp[0][0] = 1ULL; // s = l = p = 0

    auto getBit = [&](const vector<unsigned long long> &layer, int idx, int p) {
        return (layer[(size_t)idx * W + p / 64] >> (p % 64)) & 1ULL;
    };

    for (int i = 0; i < N; i++) {
        int mask = allowed[i];
        for (int s = 0; s <= i; s++) {
            for (int l = 0; l + s <= i; l++) {
                int src = pairIdx(i, s, l);
                const unsigned long long *bits = &dp[i][(size_t)src * W];
                bool any = false;
                for (int w = 0; w < W; w++) any |= bits[w] != 0;
                if (!any) continue;
                for (int c = 0; c < 4; c++) {
                    if (!(mask & (1 << c))) continue;
                    int ns = s + (c == 0), nl = l + (c == 1);
                    int dst = pairIdx(i + 1, ns, nl);
                    unsigned long long *out = &dp[i + 1][(size_t)dst * W];
                    if (c == 2) { // parrot: shift bitset left by 1
                        unsigned long long carry = 0;
                        for (int w = 0; w < W; w++) {
                            unsigned long long nc = bits[w] >> 63;
                            out[w] |= (bits[w] << 1) | carry;
                            carry = nc;
                        }
                    } else {
                        for (int w = 0; w < W; w++) out[w] |= bits[w];
                    }
                }
            }
        }
    }

    // Pick a final state with s >= l >= p.
    int fs = -1, fl = -1, fp = -1;
    for (int s = 0; s <= N && fs < 0; s++)
        for (int l = 0; l <= s && l + s <= N && fs < 0; l++) {
            int idx = pairIdx(N, s, l);
            for (int p = 0; p <= l && s + l + p <= N; p++)
                if (getBit(dp[N], idx, p)) { fs = s; fl = l; fp = p; break; }
        }

    // Reconstruct backwards.
    string ans(N, 'N');
    const char letters[4] = {'S', 'L', 'P', 'N'};
    int s = fs, l = fl, p = fp;
    for (int i = N; i >= 1; i--) {
        for (int c = 0; c < 4; c++) {
            if (!(allowed[i - 1] & (1 << c))) continue;
            int ps = s - (c == 0), pl = l - (c == 1), pp = p - (c == 2);
            if (ps < 0 || pl < 0 || pp < 0) continue;
            if (ps + pl > i - 1) continue;
            int idx = pairIdx(i - 1, ps, pl);
            if (getBit(dp[i - 1], idx, pp)) {
                ans[i - 1] = letters[c];
                s = ps; l = pl; p = pp;
                break;
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
