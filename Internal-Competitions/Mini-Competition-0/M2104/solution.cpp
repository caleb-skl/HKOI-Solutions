// M2104 Social Distancing and Lockdown Countdown
// Count rectangles whose vertices are among the points.
// Two point pairs are the two diagonals of one rectangle
// iff they share the same midpoint and the same length.
// Group all C(N,2) pairs by (doubled midpoint, squared
// length); a group of size g contributes C(g,2).
// Zero-length pairs (duplicate points) are skipped: they
// can only pair with each other and form no rectangle.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> x(N), y(N);
    for (int i = 0; i < N; i++) cin >> x[i] >> y[i];
    struct Key {
        long long mx, my;
        __int128 len2;
        bool operator<(Key const& o) const {
            if (mx != o.mx) return mx < o.mx;
            if (my != o.my) return my < o.my;
            return len2 < o.len2;
        }
        bool operator==(Key const& o) const { return mx == o.mx && my == o.my && len2 == o.len2; }
    };
    vector<Key> keys;
    keys.reserve((size_t)N * (N - 1) / 2);
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++) {
            __int128 dx = (__int128)x[i] - x[j], dy = (__int128)y[i] - y[j];
            __int128 len2 = dx * dx + dy * dy;
            if (len2 == 0) continue;
            keys.push_back({x[i] + x[j], y[i] + y[j], len2});
        }
    sort(keys.begin(), keys.end());
    long long ans = 0;
    for (size_t i = 0; i < keys.size();) {
        size_t j = i;
        while (j < keys.size() && keys[j] == keys[i]) j++;
        long long g = j - i;
        ans += g * (g - 1) / 2;
        i = j;
    }
    cout << ans << "\n";
    return 0;
}
