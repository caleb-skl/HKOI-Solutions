#include <bits/stdc++.h>
using namespace std;

// PL25I: count years y in [L, R] (y >= 2021) with y a perfect
// square and the edition y - 2016 also a perfect square.
// y = t^2, y - 2016 = s^2  =>  (t - s)(t + s) = 2016, finitely
// many solutions; enumerate the factor pairs once.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long L, R;
    if (!(cin >> L >> R)) return 0;
    vector<long long> years;
    for (long long u = 1; u * u <= 2016; u++) {
        if (2016 % u) continue;
        long long v = 2016 / u;         // u = t - s, v = t + s
        if ( ((u + v) & 1LL) ) continue;  // t, s must be integers
        long long tt = (u + v) / 2, ss = (v - u) / 2;
        if (ss < 0) continue;
        years.push_back(tt * tt);
    }
    sort(years.begin(), years.end());
    long long ans = 0;
    for (long long y : years) if (L <= y && y <= R) ans++;
    cout << ans << "\n";
    return 0;
}
