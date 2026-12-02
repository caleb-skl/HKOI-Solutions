#include <bits/stdc++.h>
using namespace std;

// NP1402: L <= 100, so enumerate every coprime pair
// (A', B') with 1 <= A', B' <= L and A'/B' >= A/B, keeping
// the one minimising A'/B' - A/B. Comparisons use exact
// cross-multiplication in 64-bit: A'/B' >= A/B iff
// A'*B >= A*B', and differences compare via
// (A1'*B - A*B1') * B2' vs (A2'*B - A*B2') * B1'.
// The minimiser is unique (equal differences force equal
// ratios, hence the same reduced pair).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("ratio.in", "r", stdin)) return 0;
    if (!freopen("ratio.out", "w", stdout)) return 0;
    long long A, B;
    int L;
    if (!(cin >> A >> B >> L)) return 0;
    long long bestA = -1, bestB = 1, bestNum = 0;  // diff = bestNum / (bestB * B)
    for (int ap = 1; ap <= L; ap++) {
        for (int bp = 1; bp <= L; bp++) {
            if (std::gcd(ap, bp) != 1) continue;
            __int128 lhs = (__int128)ap * B;   // A'/B' vs A/B
            __int128 rhs = (__int128)A * bp;
            if (lhs < rhs) continue;
            long long num = (long long)(lhs - rhs);  // (A'*B - A*B'), diff = num / (bp * B)
            if (bestA == -1) {
                bestA = ap; bestB = bp; bestNum = num;
            } else {
                __int128 l = (__int128)num * bestB;
                __int128 r = (__int128)bestNum * bp;
                if (l < r) {
                    bestA = ap; bestB = bp; bestNum = num;
                }
            }
        }
    }
    cout << bestA << ' ' << bestB << "\n";
    return 0;
}
