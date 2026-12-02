// M1838 Hit the Bubbles!
// The ball is at height t at time t, so bubble i can only be
// hit at time y_i, when the ball is at X_i = x + dx * y_i.
// Bubble i bounces on [l_i, r_i] and can be placed at any
// point of its segment at time y_i (choose the phase of the
// triangle wave), and can also avoid any single point of the
// segment. So bubble i is hittable iff X_i in [l_i, r_i], and
// avoidable always. With x shared, each positive bubble
// contributes v_i iff x in [l_i - dx*y_i, r_i - dx*y_i]: a
// max-weight interval stabbing problem, solved by a sweep.
// The witness places each wanted bubble exactly at X_i at
// time y_i via the phase phi = l + (X_i - l) - y_i of the
// unfolded motion fold(phi + t), and every other bubble at a
// segment point different from X_i.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    ll L, R, dx;
    if (!(cin >> N >> L >> R >> dx)) return 0;
    vector<ll> l(N), r(N), y(N), v(N);
    for (int i = 0; i < N; i++) cin >> l[i] >> r[i] >> y[i] >> v[i];
    // Sweep for the best x.
    vector<pair<ll,ll>> ev;  // (position, delta)
    for (int i = 0; i < N; i++) {
        if (v[i] <= 0) continue;
        ll a = max(l[i] - dx * y[i], L);
        ll b = min(r[i] - dx * y[i], R);
        if (a > b) continue;
        ev.emplace_back(a, v[i]);
        ev.emplace_back(b + 1, -v[i]);
    }
    sort(ev.begin(), ev.end());
    ll bestScore = 0, bestX = L, cur = 0;
    for (size_t i = 0; i < ev.size(); ) {
        ll pos = ev[i].first;
        while (i < ev.size() && ev[i].first == pos) { cur += ev[i].second; i++; }
        if (pos <= R && cur > bestScore) { bestScore = cur; bestX = pos; }
    }
    ll x = bestX;
    cout << bestScore << "\n" << x << "\n";
    // Witness construction.
    for (int i = 0; i < N; i++) {
        ll len = r[i] - l[i];
        ll m = 2 * len;
        ll X = x + dx * y[i];
        bool wantHit = (v[i] > 0 && l[i] <= X && X <= r[i]);
        ll target;
        if (wantHit) target = X;
        else {
            // Any segment point that is not X at time y_i.
            target = (X == l[i] ? r[i] : l[i]);
        }
        // Phase phi with fold(phi + y_i) = target, motion fold(phi + t).
        ll wstar = target - l[i];                    // in [0, len]
        ll phi = l[i] + wstar - y[i];                // unfolded start phase
        ll w0 = ((phi - l[i]) % m + m) % m;          // in [0, 2len)
        ll pos;
        char dir;
        if (w0 < len) { pos = l[i] + w0; dir = 'R'; }
        else if (w0 == len) { pos = r[i]; dir = 'L'; }
        else { pos = l[i] + (m - w0); dir = 'L'; }
        if (pos == l[i]) dir = 'R';
        if (pos == r[i]) dir = 'L';
        cout << pos << ' ' << dir << "\n";
    }
    return 0;
}
