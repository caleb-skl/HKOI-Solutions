// M1523 The Migration
// Each villager picks p_i - d_i or p_i + d_i. Minimise max - min of the
// chosen positions. An optimal interval can be taken with both ends on
// chosen points, so: sort all 2N candidate points and run a sliding
// window that always covers at least one point of every villager;
// minimise (right point - left point) over all covering windows.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> p(N), d(N);
    for (int i = 0; i < N; i++) cin >> p[i];
    for (int i = 0; i < N; i++) cin >> d[i];
    vector<pair<long long, int>> pts;
    pts.reserve(2LL * N);
    for (int i = 0; i < N; i++) {
        pts.push_back({p[i] - d[i], i});
        pts.push_back({p[i] + d[i], i});
    }
    sort(pts.begin(), pts.end());
    vector<int> cnt(N, 0);
    int covered = 0;
    long long best = LLONG_MAX;
    int l = 0;
    for (int r = 0; r < (int)pts.size(); r++) {
        if (cnt[pts[r].second]++ == 0) covered++;
        while (covered == N) {
            best = min(best, pts[r].first - pts[l].first);
            if (--cnt[pts[l].second] == 0) covered--;
            l++;
        }
    }
    cout << best << "\n";
    return 0;
}
