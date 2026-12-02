// M23BI Ice Cream Machine
// Positions 1..N; wave i forbids the interval [L_i, R_i] (never
// all of [1, N]). Moving between waves is unlimited but each step
// costs 1; minimise the total number of moves, starting anywhere.
// Let c_i(x) be the cheapest cost to survive wave i at a safe
// position x, and let g_i be its 1-Lipschitz envelope
// g_i(x) = min over safe y of c_i(y) + |x - y|. Then
// c_{i+1}(x) = g_i(x) on safe positions, and g_i is obtained from
// g_{i-1} (with g_0 = 0) by keeping it on the safe set and, on the
// forbidden interval, replacing it by the tent formed by the two
// endpoint ramps (the nearest safe points are optimal because
// g_{i-1}(y) - y is non-increasing and g_{i-1}(y) + y is
// non-decreasing). The answer is min of g_{M-1} over the last
// wave's safe set. g is piecewise linear with slopes in
// {-1, 0, +1} and is maintained as an interval map (Old Driver
// Tree): each wave costs O(log N) amortised segment operations.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int N;
struct Seg { ll val; int slope; };       // g(x) = val + slope * (x - start)
map<int, Seg> odt;                        // keyed by segment start; covers [1, N+1)

auto split(int pos) -> map<int, Seg>::iterator {
    auto it = odt.lower_bound(pos);
    if (it != odt.end() && it->first == pos) return it;
    auto it2 = prev(odt.upper_bound(pos));
    int s = it2->first;
    ll v = it2->second.val + (ll)it2->second.slope * (pos - s);
    return odt.emplace_hint(next(it2), pos, Seg{v, it2->second.slope});
}
ll pointQuery(int x) {
    auto it = prev(odt.upper_bound(x));
    return it->second.val + (ll)it->second.slope * (x - it->first);
}
ll floorDiv2(ll a) {  // floor(a / 2) for possibly negative a
    return a >= 0 ? a / 2 : -((-a + 1) / 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M;
    if (!(cin >> N >> M)) return 0;
    vector<int> L(M), R(M);
    for (int i = 0; i < M; i++) cin >> L[i] >> R[i];
    odt[1] = {0, 0};
    odt[N + 1] = {0, 0};  // sentinel
    for (int i = 0; i + 1 < M; i++) {
        int l = L[i], r = R[i];
        bool hasL = l > 1, hasR = r < N;
        ll a = hasL ? pointQuery(l - 1) : 0;
        ll b = hasR ? pointQuery(r + 1) : 0;
        auto itR = split(r + 1);
        auto itL = split(l);
        odt.erase(itL, itR);
        if (hasL && hasR) {
            ll x0 = floorDiv2(b - a + r + l);
            if (x0 < l - 1) x0 = l - 1;
            if (x0 > r) x0 = r;
            if (x0 < l) {
                odt[l] = {b + (r + 1 - l), -1};
            } else if (x0 >= r) {
                odt[l] = {a + 1, +1};
            } else {
                odt[l] = {a + 1, +1};
                odt[(size_t)x0 + 1] = {b + (r - x0), -1};
            }
        } else if (hasL) {
            odt[l] = {a + 1, +1};
        } else {  // only right endpoint
            odt[l] = {b + (r + 1 - l), -1};
        }
    }
    // Answer: min of g over the last wave's safe set.
    ll ans = (ll)4e18;
    auto rangeMin = [&](int lo, int hi) {
        if (lo > hi) return;
        auto it = prev(odt.upper_bound(lo));
        while (it != odt.end() && it->first <= hi) {
            int s = it->first;
            auto itN = next(it);
            int e = (itN == odt.end() ? N + 1 : itN->first) - 1;
            int xl = max(s, lo), xr = min(e, hi);
            if (xl <= xr) {
                ll v = (it->second.slope >= 0)
                    ? it->second.val + (ll)it->second.slope * (xl - s)
                    : it->second.val + (ll)it->second.slope * (xr - s);
                ans = min(ans, v);
            }
            it = itN;
        }
    };
    rangeMin(1, L[M - 1] - 1);
    rangeMin(R[M - 1] + 1, N);
    cout << ans << "\n";
    return 0;
}
