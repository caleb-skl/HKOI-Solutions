// M25AE A Symphony of Lights
// The set of lit skyscrapers is always a contiguous interval, and
// the building lit at time X is an endpoint of the interval of
// size X lit at that moment. So with the interval [l, r], r-l+1 = X,
// we need Y = l or Y = r:
//   Y = r  <=>  l = Y-X+1 >= 1        <=>  X <= Y
//   Y = l  <=>  r = Y+X-1 <= N
// Construction (Y = r case): light Y-X+1, Y-X+2, ..., Y (Y lands at
// time X), then the remaining left side downwards, then the right
// side upwards. The Y = l case is symmetric.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, X, Y;
    if (!(cin >> N >> X >> Y)) return 0;

    vector<long long> ans;
    if (X <= Y) {
        for (long long v = Y - X + 1; v <= Y; v++) ans.push_back(v);
        for (long long v = Y - X; v >= 1; v--) ans.push_back(v);
        for (long long v = Y + 1; v <= N; v++) ans.push_back(v);
    } else if (Y + X - 1 <= N) {
        for (long long v = Y + X - 1; v >= Y; v--) ans.push_back(v);
        for (long long v = Y + X; v <= N; v++) ans.push_back(v);
        for (long long v = Y - 1; v >= 1; v--) ans.push_back(v);
    } else {
        cout << "No\n";
        return 0;
    }
    cout << "Yes\n";
    for (size_t i = 0; i < ans.size(); i++) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << "\n";
    return 0;
}
