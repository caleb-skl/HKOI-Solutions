// M2452 Someday in the Rain
//
// Road i leads from town i to town (i+1) mod N. For a weather condition
// b (true = rainy), R_i is the final level of a walk that starts empty
// at town i, traverses all N roads clockwise, adds 1 on a rainy road
// and subtracts 1 (never below 0) on a sunny road. R_i = -1 means "no
// report". Find any b matching all reports, or report impossibility.
//
// Write s_j = +1 (rainy) / -1 (sunny), P for its prefix sums on the
// doubled array and T = P[N]. Then R_i = P[i+N] - min P over [i, i+N],
// so with d_i = R_{i+1} - R_i and D the prefix walk of d:
//   * |d_i| <= 1; d_i != 0 forces d_i = s_i;
//   * d_i = 0 (a "tie") forces s_i = sign(T), there are exactly |T|
//     ties, and min R = max(T, 0);
//   * a tie step of D is always a flat step at the global minimum
//     level of D. (All verified exhaustively for N <= 8.)
// Hence it suffices to build the walk D directly. Rotate so position 0
// holds a smallest known report rmin; then D is pinned to R_i - rmin
// at known positions. Between consecutive known positions ("gaps") the
// route is monotone with (+1,-1) bumps, except that gaps needing a
// flat step (odd spare length, or to attain the minimum level) dip to
// the bottom level B and put their flat steps there:
//   * T <= 0 (sigma = -1): B = -rmin; flat steps are unconstrained in
//     number, but the bottom must be attained - free when rmin = 0,
//     otherwise some gap must dip to B.
//   * T > 0 (sigma = +1): the number z of flat steps equals T, so
//     B = z - rmin with z <= rmin and z = S (mod 2), S = total spare;
//     feasibility of the zero budget is monotone in z, so take the
//     largest admissible z and check the per-gap capacities.
// Finally s is read off from d (flat steps take the value sigma).
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

namespace {

// Steps of one gap: walk from a to b in exactly ell steps, never below B.
// dip: descend to B, put zg flat steps there, ascend, burn the rest as
// (+1,-1) bumps. Otherwise zg must be 0 and the route is bumps followed
// by a monotone run.
vector<int> build_gap(ll a, ll b, ll ell, ll zg, ll B, bool dip) {
    vector<int> st;
    st.reserve((size_t)ell);
    if (dip) {
        ll desc = a - B, asc = b - B;
        ll q = (ell - desc - asc - zg) / 2;  // >= 0 by construction
        for (ll t = 0; t < desc; t++) st.push_back(-1);
        for (ll t = 0; t < zg; t++) st.push_back(0);
        for (ll t = 0; t < asc; t++) st.push_back(1);
        for (ll t = 0; t < q; t++) { st.push_back(1); st.push_back(-1); }
    } else {
        ll q = (ell - llabs(b - a)) / 2;
        for (ll t = 0; t < q; t++) { st.push_back(1); st.push_back(-1); }
        if (b >= a) for (ll t = 0; t < b - a; t++) st.push_back(1);
        else        for (ll t = 0; t < a - b; t++) st.push_back(-1);
    }
    return st;
}

struct Gap {
    int i;        // start position (known)
    ll ell;       // number of steps to the next known position
    ll a, b;      // pinned D values at the endpoints (R - rmin)
    ll spare;     // ell - |b - a|
    ll minR;      // min(R at endpoints)
};

// Solve in the rotated frame: R[0] = rmin is the smallest known report.
// Returns s in the rotated frame, or nullopt.
optional<vector<int>> solve_rotated(int N, const vector<ll>& R) {
    ll rmin = R[0];
    vector<int> knowns;
    for (int i = 0; i < N; i++) if (R[i] >= 0) knowns.push_back(i);
    int K = (int)knowns.size();
    vector<Gap> gaps;
    ll S = 0;
    for (int idx = 0; idx < K; idx++) {
        int i = knowns[idx], j = knowns[(idx + 1) % K];
        ll ell = (j - i + N) % N; if (ell == 0) ell = N;
        ll a = R[i] - rmin, b = R[j] - rmin;
        ll spare = ell - llabs(b - a);
        if (spare < 0) return nullopt;
        gaps.push_back({i, ell, a, b, spare, min(R[i], R[j])});
        S += spare;
    }
    int G = gaps.size();
    vector<ll> oddIdx;
    for (int g = 0; g < G; g++) if (gaps[g].spare % 2 == 1) oddIdx.push_back(g);

    auto assemble = [&](int sigma, ll B, const vector<ll>& zg,
                        const vector<char>& dip) -> vector<int> {
        vector<int> d(N, 0);
        for (int g = 0; g < G; g++) {
            vector<int> steps = build_gap(gaps[g].a, gaps[g].b, gaps[g].ell,
                                          zg[g], B, dip[g]);
            for (ll t = 0; t < gaps[g].ell; t++)
                d[(gaps[g].i + (int)t) % N] = steps[(size_t)t];
        }
        vector<int> s(N);
        for (int i = 0; i < N; i++) s[i] = d[i] != 0 ? d[i] : sigma;
        return s;
    };

    // sigma = -1 (T <= 0): B = -rmin, flat steps free in number.
    {
        ll B = -rmin;
        vector<ll> zg(G, 0);
        vector<char> dip(G, 0);
        bool ok = true;
        for (int g = 0; g < G; g++) {
            if (gaps[g].spare % 2 == 1) {
                if (gaps[g].spare < 2 * gaps[g].minR) { ok = false; break; }
                zg[g] = 1; dip[g] = 1;
            }
        }
        if (ok) {
            bool attained = (rmin == 0);
            for (int g = 0; g < G; g++) if (dip[g]) attained = true;
            if (!attained) {
                for (int g = 0; g < G; g++) {
                    if (gaps[g].spare % 2 == 0 &&
                        gaps[g].spare >= 2 * gaps[g].minR) {
                        dip[g] = 1; attained = true; break;
                    }
                }
            }
            if (attained) return assemble(-1, B, zg, dip);
        }
    }
    // sigma = +1 (T > 0): z flat steps, B = z - rmin.
    {
        ll cap_low = 0;
        for (ll g : oddIdx)
            cap_low = max(cap_low, gaps[g].minR - (gaps[g].spare - 1) / 2);
        ll lo = max({1LL, (ll)oddIdx.size(), cap_low});
        ll z = -1;
        for (ll cand = rmin; cand >= lo; cand--) {
            if (cand % 2 == S % 2) { z = cand; break; }
        }
        if (z >= 0) {
            ll B = z - rmin;
            vector<ll> maxcap(G, 0);
            bool feasible = true;
            ll capSum = 0;
            for (int g = 0; g < G; g++) {
                ll delta = gaps[g].minR - z;  // dip depth to B
                if (gaps[g].spare >= 2 * delta) maxcap[g] = gaps[g].spare - 2 * delta;
                else if (gaps[g].spare % 2 == 1) { feasible = false; break; }
                capSum += maxcap[g];
            }
            if (feasible && capSum >= z) {
                vector<ll> zg(G, 0);
                for (int g = 0; g < G; g++) if (gaps[g].spare % 2 == 1) zg[g] = 1;
                ll rem = z;
                for (int g = 0; g < G; g++) rem -= zg[g];
                for (int g = 0; g < G && rem > 0; g++) {
                    ll add = min(rem, maxcap[g] - zg[g]);
                    add -= add % 2;
                    zg[g] += add; rem -= add;
                }
                vector<char> dip(G, 0);
                for (int g = 0; g < G; g++) if (zg[g] > 0) dip[g] = 1;
                return assemble(1, B, zg, dip);
            }
        }
    }
    return nullopt;
}

}  // namespace

optional<vector<bool>> rainy_day(int N, vector<ll> R) {
    if (N == 1) {
        if (R[0] == -1 || R[0] == 0) return vector<bool>{false};
        if (R[0] == 1) return vector<bool>{true};
        return nullopt;
    }
    vector<int> known;
    for (int i = 0; i < N; i++) if (R[i] >= 0) known.push_back(i);
    if (known.empty()) return vector<bool>(N, false);  // all sunny: all R_i = 0
    for (int i : known) if (R[i] > N) return nullopt;
    int i0 = *min_element(known.begin(), known.end(),
                          [&](int x, int y) { return R[x] < R[y]; });
    vector<ll> Rr(N);
    for (int t = 0; t < N; t++) Rr[t] = R[(i0 + t) % N];
    auto sr = solve_rotated(N, Rr);
    if (!sr) return nullopt;
    vector<bool> ans(N);
    for (int t = 0; t < N; t++) ans[(i0 + t) % N] = ((*sr)[t] == 1);
    return ans;
}
