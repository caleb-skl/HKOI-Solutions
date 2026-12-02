// M1531 Unable to connect to the Internet
// The dinosaur moves right one unit per time unit. A jump lasts
// L = 2(H-1) steps; s steps into a jump its height is 1 + min(s, L-s).
// It crashes iff it is at a cactus position x_i with height <= h_i.
// The answer is W if every cactus can be crossed, otherwise
// (position of the first uncrossable cactus) - 1: any play reaching
// that cactus has crossed all previous ones, arrives at x_i - 1, and
// crashes stepping onto x_i; and no play can get further.
// Crossing is tracked with the set of jump phases the dinosaur can
// have at each cactus (a phase set is a union of disjoint intervals):
// at a cactus with height h only phases in [h, L-h] survive. Between
// cacti, phases shift by the gap; phases that would land inside the
// gap make the dinosaur grounded there, and grounded positions give
// fresh jump phases [1, x - g] at the next cactus, where g is the
// earliest landing position in the gap.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

static map<ll, ll> uniteIntervals(vector<pair<ll, ll>> ivs) {
    sort(ivs.begin(), ivs.end());
    map<ll, ll> out;
    for (auto [l, r] : ivs) {
        if (l > r) continue;
        if (!out.empty()) {
            auto it = prev(out.end());
            if (l <= it->second + 1) {
                it->second = max(it->second, r);
                continue;
            }
        }
        out[l] = r;
    }
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    ll W, H;
    if (!(cin >> N >> W >> H)) return 0;
    vector<pair<ll, ll>> cacti;
    for (int i = 0; i < N; i++) {
        ll x, h; cin >> x >> h;
        if (x <= W) cacti.push_back({x, h});
    }
    sort(cacti.begin(), cacti.end());
    if (cacti.empty()) { cout << W << "\n"; return 0; }
    ll L = 2 * (H - 1);
    if (L == 0) { cout << cacti[0].first - 1 << "\n"; return 0; }
    map<ll, ll> air; // phases at the previous cactus
    ll prevX = 1;
    for (size_t i = 0; i < cacti.size(); i++) {
        ll x = cacti[i].first, h = cacti[i].second;
        ll d = x - prevX;
        vector<pair<ll, ll>> cand;
        bool grounded = false;
        ll g = 0;
        if (i == 0) {
            grounded = true;
            g = 1;
        } else if (!air.empty()) {
            ll sMax = air.rbegin()->second;
            // carry-over phases
            for (auto [l, r] : air) {
                ll nl = l + d, nr = min(r + d, L - 1);
                if (nl <= L - 1) cand.push_back({nl, nr});
            }
            if (sMax > L - d) { // some jump lands strictly inside the gap
                grounded = true;
                g = prevX + L - sMax;
            }
        }
        if (grounded) {
            ll top = min(L - 1, x - g);
            if (top >= 1) cand.push_back({1, top});
        }
        map<ll, ll> merged = uniteIntervals(cand);
        map<ll, ll> nxt;
        for (auto [l, r] : merged) {
            ll nl = max(l, h), nr = min(r, L - h);
            if (nl <= nr) nxt[nl] = nr;
        }
        if (nxt.empty()) {
            cout << x - 1 << "\n";
            return 0;
        }
        air = nxt;
        prevX = x;
    }
    cout << W << "\n";
    return 0;
}
