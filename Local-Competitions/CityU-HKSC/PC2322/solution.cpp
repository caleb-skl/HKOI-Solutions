#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// PC2322 (reading (a) of rule 3: a box containing two or
// more dishes must have total <= half its capacity).
// The only multi-dish patterns are then:
//   4-box: {1,1};  6-box: {1,1,1}, {1,2}, {1,1}.
// Everything else is single-dish packing, done optimally
// by the staged greedy Sgl (largest dish first into the
// smallest box that fits). The pattern counts are chosen
// by candidate/threshold search (the objective is
// piecewise linear in each count with breakpoints at the
// greedy's stage demands) plus a local search.

ll Sgl(ll c1, ll c2, ll c3, ll c4, ll c5, ll c6, ll b1, ll b2, ll b4, ll b6) {
    ll val = 0, t;
    t = min(c6, b6); val += 6 * t; b6 -= t;
    t = min(c5, b6); val += 5 * t; b6 -= t;
    t = min(c4, b4); val += 4 * t; b4 -= t; c4 -= t;
    t = min(c4, b6); val += 4 * t; b6 -= t;
    t = min(c3, b4); val += 3 * t; b4 -= t; c3 -= t;
    t = min(c3, b6); val += 3 * t; b6 -= t;
    t = min(c2, b2); val += 2 * t; b2 -= t; c2 -= t;
    t = min(c2, b4); val += 2 * t; b4 -= t; c2 -= t;
    t = min(c2, b6); val += 2 * t; b6 -= t;
    t = min(c1, b1); val += t; b1 -= t; c1 -= t;
    t = min(c1, b2); val += t; b2 -= t; c1 -= t;
    t = min(c1, b4); val += t; b4 -= t; c1 -= t;
    t = min(c1, b6); val += t; b6 -= t;
    return val;
}

ll C1, C2, C3, C4, C5, C6, B1, B2, B4, B6;

// Evaluate pattern counts: x = {1,1}@4, z = {1,2}@6,
// s = total multi 6-boxes beyond z (split into y triples
// {1,1,1} and w pairs {1,1}: for fixed s the best split
// maximises y, since pack value and ones used both grow
// with y and the singles term is flat or increasing in y).
ll evaluate(ll x, ll z, ll s, ll& outY, ll& outW) {
    if (x < 0 || z < 0 || s < 0) return -1;
    ll o = C1 - 2 * x - z;              // ones left for 6-box multi + singles
    ll b6 = B6 - z;                     // 6-boxes left after z
    if (o < 0 || b6 < 0) return -1;
    if (s < 0 || s > b6 || 2 * s > o) return -1;
    ll y = min(s, o - 2 * s);           // triples
    if (y < 0) return -1;
    ll w = s - y;
    ll onesUsed = 2 * x + z + 3 * y + 2 * w;
    ll val = 2 * x + 3 * z + 3 * y + 2 * w +
             Sgl(C1 - onesUsed, C2 - z, C3, C4, C5, C6, B1, B2, B4 - x, b6 - s);
    outY = y; outW = w;
    return val;
}

void addCand(vector<ll>& v, ll val, ll lo, ll hi) {
    for (ll d = -2; d <= 2; d++) {
        ll t = val + d;
        if (t >= lo && t <= hi) v.push_back(t);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N, b1, b2, b4, b6;
    if (!(cin >> N >> b1 >> b2 >> b4 >> b6)) return 0;
    ll c[7] = {};
    for (ll i = 0; i < N; i++) { int p; cin >> p; c[p]++; }
    C1 = c[1]; C2 = c[2]; C3 = c[3]; C4 = c[4]; C5 = c[5]; C6 = c[6];
    B1 = b1; B2 = b2; B4 = b4; B6 = b6;

    ll best = Sgl(C1, C2, C3, C4, C5, C6, B1, B2, B4, B6);
    ll bx = 0, bz = 0, bs = 0;

    ll xmax = min(B4, C1 / 2);
    vector<ll> xcand = {0, xmax};
    // thresholds: 4-boxes left crossing dish demands; ones crossing small values
    for (ll t : {C4, C4 + C3, C4 + C3 + C2}) addCand(xcand, B4 - t, 0, xmax);
    for (ll o = 0; o <= 8; o++) if ((C1 - o) % 2 == 0) addCand(xcand, (C1 - o) / 2, 0, xmax);
    addCand(xcand, xmax / 2, 0, xmax);
    sort(xcand.begin(), xcand.end());
    xcand.erase(unique(xcand.begin(), xcand.end()), xcand.end());

    // cumulative demands on the 6-box argument of Sgl
    vector<ll> cum;
    {
        ll s = 0;
        for (ll d : {C6, C5, C4, C3, C2}) { s += d; cum.push_back(s); }
    }

    for (ll x : xcand) {
        ll zmax = min({B6, C2, C1 - 2 * x});
        if (zmax < 0) continue;
        vector<ll> zcand = {0, zmax};
        for (ll t : cum) addCand(zcand, B6 - t, 0, zmax);
        for (ll o = 0; o <= 8; o++) addCand(zcand, (C1 - 2 * x) - o, 0, zmax);
        addCand(zcand, zmax / 2, 0, zmax);
        sort(zcand.begin(), zcand.end());
        zcand.erase(unique(zcand.begin(), zcand.end()), zcand.end());
        for (ll z : zcand) {
            ll o = C1 - 2 * x - z;
            ll b6 = B6 - z;
            ll smax = min(b6, o / 2);
            if (smax < 0) continue;
            vector<ll> scand = {0, smax};
            for (ll t : cum) addCand(scand, b6 - t, 0, smax);
            addCand(scand, o / 3, 0, smax);
            addCand(scand, smax / 2, 0, smax);
            sort(scand.begin(), scand.end());
            scand.erase(unique(scand.begin(), scand.end()), scand.end());
            for (ll s : scand) {
                ll y, w;
                ll v = evaluate(x, z, s, y, w);
                if (v > best) { best = v; bx = x; bz = z; bs = s; }
            }
        }
    }
    // local search around the best point
    for (int iter = 0; iter < 64; iter++) {
        bool improved = false;
        for (ll dx = -1; dx <= 1; dx++) for (ll dz = -1; dz <= 1; dz++) for (ll ds = -1; ds <= 1; ds++) {
            if (!dx && !dz && !ds) continue;
            ll y, w;
            ll v = evaluate(bx + dx, bz + dz, bs + ds, y, w);
            if (v > best) { best = v; bx += dx; bz += dz; bs += ds; improved = true; }
        }
        if (!improved) break;
    }
    cout << best << "\n";
    return 0;
}
