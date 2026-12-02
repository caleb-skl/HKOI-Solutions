// PL22K - Karaoke
// The screen locks T seconds after entry; no song may start once it is
// locked, so the Golden Song (768 s, always the last song) must start
// at time <= T-1, i.e. the additional songs played before it may total
// at most T-1 seconds. Per the printed sample 1 (see README: the
// statement's "cannot play the same song twice" contradicts the
// sample's own explanation and output), up to 3 additional plays are
// allowed, each play independently choosing any of A, B, C.
// Answer = (best total of <= 3 plays with sum <= T-1) + 768.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long T, A, B, C;
    if (!(cin >> T >> A >> B >> C)) return 0;
    long long lim = T - 1;
    long long best = 0;
    long long v[3] = {A, B, C};
    for (int x = 0; x <= 3; x++)
        for (int y = 0; y <= 3 - x; y++)
            for (int z = 0; z <= 3 - x - y; z++) {
                __int128 sum = (__int128)x * v[0] + (__int128)y * v[1] + (__int128)z * v[2];
                if (sum <= lim && sum > best) best = (long long)sum;
            }
    cout << best + 768 << "\n";
    return 0;
}
