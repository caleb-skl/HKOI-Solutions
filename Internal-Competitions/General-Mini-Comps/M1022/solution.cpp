// M1022 Photo
// Count the axis-aligned W x H rectangles whose four corners are
// all among the given points.  Put the points in a hash set; each
// point as the bottom-left corner determines the other three
// corners, so the count is O(N) on average.  W, H >= 1, so every
// rectangle is counted exactly once.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long W, H;
    cin >> W >> H;
    vector<pair<long long, long long>> pts(N);
    unordered_set<long long> S;
    S.reserve(2 * N);
    const long long OFF = 2000000005LL; // x + OFF and y + OFF lie in [5, 2^32)
    auto key = [&](long long x, long long y) {
        return ((x + OFF) << 32) | (unsigned int)(y + OFF);
    };
    for (int i = 0; i < N; i++) {
        long long x, y;
        cin >> x >> y;
        pts[i] = {x, y};
        S.insert(key(x, y));
    }
    long long ans = 0;
    for (auto [x, y] : pts) {
        if (S.count(key(x + W, y)) && S.count(key(x, y + H)) && S.count(key(x + W, y + H))) ans++;
    }
    cout << ans << "\n";
    return 0;
}
