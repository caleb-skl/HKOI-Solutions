// M0611 Relocation
// Workers bounce between the old library (0) and the new one
// (M) at 1 m/s; a carrier walks east, an empty worker west, and
// a meeting swaps the book and both directions.  By the usual
// ants-on-a-plank argument the set of worker positions is the
// same if workers pass through each other instead -- and the
// book flow is identical too, since the eastbound trajectory
// always carries the book.  So a book, once picked up, reaches
// M exactly M seconds later, and a book carried initially by a
// worker at x arrives at M - x.  Pickups happen at worker
// arrivals at 0: a worker starting empty first arrives at x,
// one starting with a book at 2M - x, and every 2M after that.
// The answer is max(last initial delivery, (time of the B-th
// arrival at 0) + M); the B-th arrival is found by binary
// search over the merged arithmetic sequences.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 N, M, B;
    if (!(cin >> N >> M >> B)) return 0;
    vector<i64> t0;
    i64 initLast = 0;
    for (int i = 0; i < N; i++) {
        i64 x, b;
        cin >> x >> b;
        if (b == 1) {
            initLast = max(initLast, M - x);
            t0.push_back(2 * M - x);
        } else {
            t0.push_back(x);
        }
    }
    i64 period = 2 * M;
    auto countLE = [&](i64 T) -> i64 {
        __int128 total = 0;
        for (i64 s : t0) {
            if (T >= s) {
                total += (T - s) / period + 1;
                if (total >= B) return B;
            }
        }
        return (i64)total;
    };
    i64 lo = 0, hi = 4e12; // countLE(hi) >= B guaranteed (workers bounce forever)
    while (lo < hi) {
        i64 mid = lo + (hi - lo) / 2;
        if (countLE(mid) >= B) hi = mid;
        else lo = mid + 1;
    }
    i64 ans = max(initLast, lo + M);
    cout << ans << "\n";
    return 0;
}
