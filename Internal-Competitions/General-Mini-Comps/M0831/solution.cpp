// M0831 Plastic Chain
// Maximum number of the given points on a single straight
// line.  For each point, group the vectors to all other points
// by reduced direction (sign normalised); the largest group
// plus the point itself (and any duplicates of it, which lie
// on every line through it) is the best line through that
// point.  N <= 2000, so O(N^2 log N) is fast enough.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> x(N), y(N);
    for (int i = 0; i < N; i++) cin >> x[i] >> y[i];
    if (N <= 1) {
        cout << N << "\n";
        return 0;
    }
    int ans = 1;
    vector<pair<int, int>> dirs;
    dirs.reserve(N);
    for (int i = 0; i < N; i++) {
        dirs.clear();
        int dup = 0;
        for (int j = 0; j < N; j++) {
            if (j == i) continue;
            int dx = x[j] - x[i], dy = y[j] - y[i];
            if (dx == 0 && dy == 0) { dup++; continue; }
            int g = std::gcd(abs(dx), abs(dy));
            dx /= g; dy /= g;
            if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }
            dirs.emplace_back(dx, dy);
        }
        sort(dirs.begin(), dirs.end());
        int best = 0, run = 0;
        for (size_t k = 0; k < dirs.size(); k++) {
            run = (k > 0 && dirs[k] == dirs[k - 1]) ? run + 1 : 1;
            best = max(best, run);
        }
        ans = max(ans, best + 1 + dup);
    }
    cout << ans << "\n";
    return 0;
}
