// M24BI Ideal Triples
// A pair of points fails to see each other ("blocked") iff a third
// point lies on the segment between them, which happens only
// inside collinear groups. Count triples whose three pairs are
// all visible or all blocked.
//
// Let degB(p) = number of blocked partners of p. For a line
// through p, the blocked partners on it are all points of the
// line except the nearest one on each occupied side, so degB(p)
// follows from grouping the other points by reduced direction.
// With B = total blocked pairs, S2 = sum_p C(degB(p), 2) and
// W = sum_p C(degV(p), 2) for degV(p) = N-1-degB(p), writing T_k
// for the number of triples with exactly k blocked pairs:
//   T_0+T_1+T_2+T_3 = C(N,3)
//   T_1+2T_2+3T_3   = B(N-2)
//   T_2+3T_3       = S2
//   3T_0+T_1       = W
// Solving for T_0 + T_3, the T_3 terms cancel:
//   answer = (W - B(N-2) + 2*S2) / 3.
// 64-bit throughout (the answer can exceed 2^31).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> X(N), Y(N);
    for (int i = 0; i < N; i++) cin >> X[i] >> Y[i];
    long long B = 0, S2 = 0, W = 0;
    struct Dir { uint64_t key; int side; };
    vector<Dir> dirs;
    dirs.reserve(N - 1);
    for (int p = 0; p < N; p++) {
        dirs.clear();
        for (int q = 0; q < N; q++) {
            if (q == p) continue;
            int dx = X[q] - X[p], dy = Y[q] - Y[p];
            int g = std::gcd(std::abs(dx), std::abs(dy));
            int rx = dx / g, ry = dy / g;
            int side = 0;
            // Canonical direction: first nonzero component positive.
            if (rx < 0 || (rx == 0 && ry < 0)) { rx = -rx; ry = -ry; side = 1; }
            uint64_t key = (uint64_t)(uint32_t)(rx ^ INT32_MIN) << 32 |
                           (uint64_t)(uint32_t)(ry ^ INT32_MIN);
            dirs.push_back({key, side});
        }
        sort(dirs.begin(), dirs.end(), [](const Dir &a, const Dir &b) {
            return a.key < b.key;
        });
        long long degB = 0;
        for (size_t i = 0; i < dirs.size(); ) {
            size_t j = i;
            long long cntSide[2] = {0, 0};
            while (j < dirs.size() && dirs[j].key == dirs[i].key) {
                cntSide[dirs[j].side]++;
                j++;
            }
            long long t = cntSide[0] + cntSide[1];
            long long sides = (cntSide[0] > 0) + (cntSide[1] > 0);
            degB += t - sides;
            i = j;
        }
        B += degB;
        S2 += degB * (degB - 1) / 2;
        long long degV = (N - 1) - degB;
        W += degV * (degV - 1) / 2;
    }
    B /= 2;
    long long ans = (W - B * (N - 2) + 2 * S2) / 3;
    cout << ans << "\n";
    return 0;
}
