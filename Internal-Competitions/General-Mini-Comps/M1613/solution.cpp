// M1613 Fair Patrol
// Split the array into 3 nonempty contiguous segments to
// minimise (max - min) of the three segment sums.  With prefix
// sums P and cuts i < j, the sums are P[i], P[j]-P[i], S-P[j].
// For fixed j the third sum is fixed and the first two trade
// off along P[i]; the best i lies near where P[i] balances
// P[j]-P[i], or where P[i] or P[j]-P[i] equals the third sum.
// Binary search those kink points and check a small window.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> P(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        long long a;
        cin >> a;
        P[i] = P[i - 1] + a;
    }
    long long S = P[N];
    long long best = LLONG_MAX;
    auto upd = [&](long long x, long long y, long long z) {
        long long mx = max({x, y, z});
        long long mn = min({x, y, z});
        best = min(best, mx - mn);
    };
    // cuts: segment1 = P[1..i], segment2 = P[i+1..j], segment3 = rest
    // prefix indices: x = P[i], y = P[j] - P[i], z = S - P[j], 1 <= i < j <= N-1
    for (int j = 2; j <= N - 1; j++) {
        long long z = S - P[j];
        long long Pj = P[j];
        // candidate i values from three balance targets for P[i]:
        long long targets[3] = {Pj / 2, z, Pj - z};
        for (long long t : targets) {
            int lo = lower_bound(P.begin() + 1, P.begin() + j, t) - P.begin();
            for (int di = -2; di <= 2; di++) {
                int i = lo + di;
                if (i < 1 || i > j - 1) continue;
                upd(P[i], Pj - P[i], z);
            }
        }
    }
    cout << best << "\n";
    return 0;
}
