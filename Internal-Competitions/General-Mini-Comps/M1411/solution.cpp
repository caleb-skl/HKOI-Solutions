// M1411 Hotel Booking
// Person i (budget b_i) booked into a room of price p pays part of the
// price personally and the rest from the shared lottery pool a; the
// split is free. A matching is feasible iff the total deficit
// sum max(0, p - b) over booked pairs is at most a, and for a booking
// with total price P the minimum total personal spending is
// max(0, P - a). For a fixed number x of bookings, the deficit is
// minimised by the x cheapest rooms and the x largest budgets, paired
// in the same sorted order (the cost max(0, p - b) is Monge), and the
// total price is minimised by the x cheapest rooms. Feasibility is
// monotone in x, so binary search gives the maximum x; the answer is
// x and max(0, (sum of x cheapest prices) - a).
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    ll a;
    if (!(cin >> n >> m >> a)) return 0;
    vector<ll> b(n), p(m);
    for (int i = 0; i < n; i++) cin >> b[i];
    for (int i = 0; i < m; i++) cin >> p[i];
    sort(b.begin(), b.end());
    sort(p.begin(), p.end());
    vector<ll> pref(m + 1, 0);
    for (int i = 0; i < m; i++) pref[i + 1] = pref[i] + p[i];
    auto deficit = [&](int x) -> ll {
        // x cheapest rooms vs x largest budgets, paired in sorted order
        __int128 d = 0;
        for (int j = 0; j < x; j++) {
            ll room = p[j];
            ll bud = b[n - x + j];
            if (room > bud) d += room - bud;
        }
        return d > (__int128)4e18 ? (ll)4e18 : (ll)d;
    };
    int lo = 0, hi = min(n, m);
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (deficit(mid) <= a) lo = mid; else hi = mid - 1;
    }
    int x = lo;
    if (x == 0) {
        cout << "0 0\n";
        return 0;
    }
    ll P = pref[x];
    ll y = P > a ? P - a : 0;
    cout << x << ' ' << y << "\n";
    return 0;
}
