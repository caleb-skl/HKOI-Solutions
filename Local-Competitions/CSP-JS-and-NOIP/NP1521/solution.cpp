#include <bits/stdc++.h>
using namespace std;

// NP1521: binary search the answer d. For a candidate d,
// greedily keep every stone that is at least d from the last
// kept one and remove the others; d is feasible iff the
// number removed is at most M (removing a stone can never
// hurt, so the greedy count is minimal).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("stone.in", "r", stdin)) return 0;
    if (!freopen("stone.out", "w", stdout)) return 0;
    long long L;
    int N, M;
    if (!(cin >> L >> N >> M)) return 0;
    vector<long long> pos(N + 2);
    pos[0] = 0;
    for (int i = 1; i <= N; i++) cin >> pos[i];
    pos[N + 1] = L;
    auto feasible = [&](long long d) {
        // Walk all stones including the finish. If a gap is
        // < d, remove the stone at its end and count it; for
        // the finish itself the count stands for removing the
        // last kept stone instead, which always repairs the
        // final gap (the two merged gaps are each >= d apart
        // in total). Feasible iff the count is at most M.
        int removed = 0;
        long long last = 0;
        for (int i = 1; i <= N + 1; i++) {
            if (pos[i] - last < d) {
                removed++;
                if (removed > M) return false;
            } else {
                last = pos[i];
            }
        }
        return true;
    };
    long long lo = 1, hi = L, ans = 1;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (feasible(mid)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    cout << ans << "\n";
    return 0;
}
