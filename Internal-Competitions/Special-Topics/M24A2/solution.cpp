// M24A2 Mineral Deposits (BOI 2023). Interactive.
// k hidden deposits in [-b, b]^2; a wave sends probes and gets
// back the sorted multiset of ALL Manhattan distances from the
// probes to the deposits.
//
// Rotate coordinates: u = x + y, v = x - y. Manhattan distance
// is L-infinity distance in (u, v): |dx| + |dy| = max(|du|, |dv|)
// because {|du|, |dv|} = {|dx| + |dy|, ||dx| - |dy||}.
//
// Wave 1: a probe at (10^8, 10^8) has distance 2*10^8 - u, so
// its response gives the multiset U of u-coordinates. When the
// distance bands stay disjoint, two more probes join wave 1:
// the origin (statistic |x| + |y| = max(|u|, |v|)) and the far
// probe (10^8, -5*10^7), whose distance max(5*10^7 - u,
// 15*10^7 - v) depends on the pairing of u and v, not just on
// the separate multisets.
// Wave 2: a probe at (10^8, -10^8) gives the multiset V of
// v-coordinates (distance 2*10^8 - v). More probes are added
// greedily while their bands stay disjoint and inside the
// probe square: the far probe (10^8, 5*10^7) (statistic
// max(15*10^7 - u, 5*10^7 - v), also pairing-sensitive), one
// bounded probe inside the square (a genuinely two-dimensional
// statistic), the probe (C, C) in (u, v) whose distance is
// C - min(u, v), and the probe (D, -D) in (u, v) whose
// distance is D - min(u, -v).
// A backtracking search then finds the bijections U -> V
// (only pairs with u = v (mod 2) and (x, y) in [-b, b]^2 are
// real points) consistent with every collected multiset.
// If the matching is not unique and waves remain, the next
// wave probes every candidate point used by some consistent
// matching. Ambiguity between matchings comes from
// (u, v)-rectangles - corners (u1, v1), (u2, v2) versus
// (u1, v2), (u2, v1) - and for such a rectangle the distance
// pair to ANY probe derived from candidate points coincides
// between the two configurations, so candidate probes alone
// can never separate them. The wave therefore also probes
// points strictly inside every disputed rectangle, at
// asymmetric fractions of the gaps and at offsets scaled by
// the smaller gap, which do separate them. The merged
// response (multiset union of distances from those probes)
// is added as a constraint and the search repeated. Any
// ambiguity left after the last wave (possible when w = 2,
// where the collected statistics can have several consistent
// matchings) is resolved by taking the first matching found.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll LIM = 100000000LL;

int b, K, W;
int wavesUsed = 0;
ll probesUsed = 0;

vector<ll> wave(const vector<pair<ll,ll>>& probes) {
    cout << "?";
    for (auto& p : probes) cout << ' ' << p.first << ' ' << p.second;
    cout << endl;
    wavesUsed++;
    probesUsed += (ll)probes.size();
    vector<ll> resp((size_t)K * probes.size());
    for (auto& x : resp) cin >> x;
    return resp;
}

struct MaxStat { ll PU, PV; map<ll,int> rem; };

struct Search {
    ll BND = 0;
    vector<ll> U, V;
    map<ll,int> cMin, cMin2, cAbs, cBP;
    bool hasMin = false, hasMin2 = false, hasAbs = false, hasBP = false;
    ll bpX = 0, bpY = 0;
    vector<MaxStat> maxStats;
    vector<pair<ll,ll>> probes3;
    unordered_map<ll,int> unionRem;
    bool hasUnion = false;
    vector<vector<ll>> pairDists; // [i*K+j]: sorted distances of point (U[i], V[j]) to probes3
    vector<int> assignV;
    vector<char> usedV;
    vector<vector<int>> solutions;
    int solCap = 2;
    ll nodeBudget = 4000000;
    set<pair<ll,ll>> candidatePairs;

    void dfs(int i) {
        if ((int)solutions.size() >= solCap || nodeBudget <= 0) return;
        if (i == K) {
            solutions.push_back(assignV);
            for (int t = 0; t < K; t++) candidatePairs.insert({U[t], V[assignV[t]]});
            return;
        }
        nodeBudget--;
        ll u = U[i];
        int prevV = -1;
        for (int j = 0; j < K; j++) {
            if (usedV[j]) continue;
            ll v = V[j];
            if (prevV >= 0 && v == V[prevV]) continue;
            prevV = j;
            if ( (((u - v) % 2) + 2) % 2 != 0 ) continue;
            ll x = (u + v) / 2, y = (u - v) / 2;
            if (x < -BND || x > BND || y < -BND || y > BND) continue;
            bool ok = true;
            ll kMin = min(u, v), kMin2 = min(u, -v), kAbs = llabs(x) + llabs(y), kBP = llabs(x - bpX) + llabs(y - bpY);
            if (hasMin) { auto it = cMin.find(kMin); if (it == cMin.end() || it->second == 0) ok = false; }
            if (ok && hasMin2) { auto it = cMin2.find(kMin2); if (it == cMin2.end() || it->second == 0) ok = false; }
            if (ok && hasAbs) { auto it = cAbs.find(kAbs); if (it == cAbs.end() || it->second == 0) ok = false; }
            if (ok && hasBP) { auto it = cBP.find(kBP); if (it == cBP.end() || it->second == 0) ok = false; }
            ll mkey[2]; int nm = (int)maxStats.size();
            for (int t = 0; ok && t < nm; t++) {
                mkey[t] = max(maxStats[t].PU - u, maxStats[t].PV - v);
                auto it = maxStats[t].rem.find(mkey[t]);
                if (it == maxStats[t].rem.end() || it->second == 0) ok = false;
            }
            const vector<ll>* subPtr = nullptr;
            if (ok && hasUnion) {
                subPtr = &pairDists[(size_t)i * K + j];
                const vector<ll>& sub = *subPtr;
                for (size_t t = 0; t < sub.size() && ok; ) {
                    size_t t2 = t;
                    while (t2 < sub.size() && sub[t2] == sub[t]) t2++;
                    auto it = unionRem.find(sub[t]);
                    if (it == unionRem.end() || it->second < (int)(t2 - t)) ok = false;
                    t = t2;
                }
            }
            if (!ok) continue;
            usedV[j] = 1; assignV[i] = j;
            if (hasMin) cMin[kMin]--;
            if (hasMin2) cMin2[kMin2]--;
            if (hasAbs) cAbs[kAbs]--;
            if (hasBP) cBP[kBP]--;
            for (int t = 0; t < nm; t++) maxStats[t].rem[mkey[t]]--;
            if (hasUnion) for (ll d : *subPtr) unionRem[d]--;
            dfs(i + 1);
            if (hasMin) cMin[kMin]++;
            if (hasMin2) cMin2[kMin2]++;
            if (hasAbs) cAbs[kAbs]++;
            if (hasBP) cBP[kBP]++;
            for (int t = 0; t < nm; t++) maxStats[t].rem[mkey[t]]++;
            if (hasUnion) for (ll d : *subPtr) unionRem[d]++;
            usedV[j] = 0;
            if ((int)solutions.size() >= solCap || nodeBudget <= 0) return;
        }
    }
};

// Split a merged response into per-probe bands.
// bands: (lo, hi) per probe, pairwise disjoint. Returns per-probe value lists.
vector<vector<ll>> splitBands(const vector<ll>& resp, const vector<pair<ll,ll>>& bands) {
    vector<vector<ll>> per(bands.size());
    for (ll d : resp)
        for (size_t i = 0; i < bands.size(); i++)
            if (d >= bands[i].first && d <= bands[i].second) { per[i].push_back(d); break; }
    return per;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> b >> K >> W)) return 0;
    vector<MaxStat> maxStats;
    // ---- Wave 1: U + origin + far max-probe, band permitting
    struct WP { pair<ll,ll> xy; ll lo, hi; int kind; ll PU, PV; };
    // kind: 0 = axis (U or V), 3 = origin/abs, 4 = max-probe
    vector<WP> w1 = { {{LIM, LIM}, 2 * LIM - 2LL * b, 2 * LIM + 2LL * b, 0, 0, 0} };
    auto tryAddW = [&](vector<WP>& vec, pair<ll,ll> xy, ll lo, ll hi, int kind, ll PU, ll PV) {
        if (llabs(xy.first) > LIM || llabs(xy.second) > LIM) return;
        for (auto& in : vec) if (lo <= in.hi && in.lo <= hi) return;
        vec.push_back({xy, lo, hi, kind, PU, PV});
    };
    tryAddW(w1, {0, 0}, 0, 2LL * b, 3, 0, 0);
    tryAddW(w1, {LIM, -LIM / 2}, LIM / 2 - 2LL * b, 3 * LIM / 2 + 2LL * b, 4, LIM / 2, 3 * LIM / 2);
    vector<pair<ll,ll>> probes1, bands1v;
    for (auto& p : w1) { probes1.push_back(p.xy); bands1v.push_back({p.lo, p.hi}); }
    vector<ll> r1 = wave(probes1);
    sort(r1.begin(), r1.end());
    auto per1 = splitBands(r1, bands1v);
    vector<ll> U; map<ll,int> cAbs; bool hasAbs = false;
    for (size_t i = 0; i < w1.size(); i++) {
        if (w1[i].kind == 0) for (ll d : per1[i]) U.push_back(2 * LIM - d);
        if (w1[i].kind == 3) { hasAbs = true; for (ll d : per1[i]) cAbs[d]++; }
        if (w1[i].kind == 4) { MaxStat ms; ms.PU = w1[i].PU; ms.PV = w1[i].PV; for (ll d : per1[i]) ms.rem[d]++; maxStats.push_back(ms); }
    }
    sort(U.begin(), U.end());
    // ---- Wave 2: V + far max-probe + bounded probe + min + min2
    vector<WP> w2 = { {{LIM, -LIM}, 2 * LIM - 2LL * b, 2 * LIM + 2LL * b, 0, 0, 0} };
    ll C = 6LL * b + 2, D = 10LL * b + 4;
    ll bpX = b / 2 + 1, bpY = -(b / 3) - 1;
    tryAddW(w2, {LIM, LIM / 2}, LIM / 2 - 2LL * b, 3 * LIM / 2 + 2LL * b, 4, 3 * LIM / 2, LIM / 2);
    tryAddW(w2, {bpX, bpY}, 0, 4LL * b, 3, 0, 0);
    tryAddW(w2, {C, 0}, C - 2LL * b, C + 2LL * b, 1, C, 0);
    tryAddW(w2, {0, D}, D - 2LL * b, D + 2LL * b, 2, D, 0);
    vector<pair<ll,ll>> probes2, bands2v;
    for (auto& p : w2) { probes2.push_back(p.xy); bands2v.push_back({p.lo, p.hi}); }
    vector<ll> r2 = wave(probes2);
    sort(r2.begin(), r2.end());
    auto per2 = splitBands(r2, bands2v);
    vector<ll> V; map<ll,int> cMin, cMin2, cBP;
    bool hasMin = false, hasMin2 = false, hasBP = false;
    for (size_t i = 0; i < w2.size(); i++) {
        if (w2[i].kind == 0) for (ll d : per2[i]) V.push_back(2 * LIM - d);
        if (w2[i].kind == 1) { hasMin = true; for (ll d : per2[i]) cMin[w2[i].PU - d]++; }
        if (w2[i].kind == 2) { hasMin2 = true; for (ll d : per2[i]) cMin2[w2[i].PU - d]++; }
        if (w2[i].kind == 3) { hasBP = true; for (ll d : per2[i]) cBP[d]++; }
        if (w2[i].kind == 4) { MaxStat ms; ms.PU = w2[i].PU; ms.PV = w2[i].PV; for (ll d : per2[i]) ms.rem[d]++; maxStats.push_back(ms); }
    }
    sort(V.begin(), V.end());
    // ---- Matching search
    Search S;
    S.BND = b; S.U = U; S.V = V;
    S.cMin = cMin; S.cMin2 = cMin2; S.cAbs = cAbs; S.cBP = cBP;
    S.hasMin = hasMin; S.hasMin2 = hasMin2; S.hasAbs = hasAbs; S.hasBP = hasBP;
    S.bpX = bpX; S.bpY = bpY; S.maxStats = maxStats;
    S.solCap = 6;
    S.assignV.assign(K, -1); S.usedV.assign(K, 0);
    S.dfs(0);
    // ---- Extra waves with candidate-point probes if ambiguous
    while ((int)S.solutions.size() > 1 && wavesUsed < W) {
        vector<pair<ll,ll>> cand;
        set<pair<ll,ll>> seenCand;
        auto addPt = [&](ll x, ll y) {
            pair<ll,ll> p = {x, y};
            if (llabs(x) <= LIM && llabs(y) <= LIM && seenCand.insert(p).second)
                cand.push_back(p);
        };
        for (auto& pr : S.candidatePairs) {
            ll u = pr.first, v = pr.second;
            addPt((u + v) / 2, (u - v) / 2);
        }
        // Ambiguity between two matchings comes from (u, v)-rectangles:
        // corners (u1, v1), (u2, v2) versus (u1, v2), (u2, v1). For a
        // probe, the pair of L-infinity distances to the two corners
        // coincides for the two configurations whenever the probe's
        // (U, V) keeps one gap dominant - which holds for all probes
        // derived from candidate points. A probe strictly inside the
        // rectangle at asymmetric fractions (1/4, 1/8) and (1/8, 1/4)
        // separates the configurations unless the gaps are in an exact
        // ratio, which the second probe covers by symmetry.
        if (S.solutions.size() >= 2) {
            // rows disputed by ANY pair of found solutions, with the
            // v-range each row takes across all found solutions
            vector<int> disp;
            for (int i = 0; i < K; i++) {
                bool d = false;
                for (size_t a = 1; a < S.solutions.size(); a++)
                    if (S.solutions[a][i] != S.solutions[0][i]) d = true;
                if (d) disp.push_back(i);
            }
            auto addUV = [&](ll UU, ll VV) {
                if ( ((UU + VV) & 1LL) ) UU += 1; // x, y must be integers
                addPt((UU + VV) / 2, (UU - VV) / 2);
            };
            for (size_t a = 0; a < disp.size(); a++)
                for (size_t c = a + 1; c < disp.size(); c++) {
                    int i1 = disp[a], i2 = disp[c];
                    ll uLo = min(U[i1], U[i2]), uHi = max(U[i1], U[i2]);
                    ll vLo = LLONG_MAX, vHi = LLONG_MIN;
                    for (auto& s : S.solutions) {
                        vLo = min({vLo, V[s[i1]], V[s[i2]]});
                        vHi = max({vHi, V[s[i1]], V[s[i2]]});
                    }
                    if (uHi == uLo || vHi == vLo) continue;
                    ll g = uHi - uLo, h = vHi - vLo, s = min(g, h);
                    // fraction probes (work when the gaps are comparable)
                    addUV(uLo + g / 4, vLo + h / 8);
                    addUV(uLo + g / 8, vLo + h / 4);
                    addUV(uLo + g / 3, vLo + h / 5);
                    // small-scale probes: offset by the SMALLER gap in both
                    // coordinates, so one distance stays u-dominated and the
                    // other v-dominated even for very flat rectangles
                    addUV(uLo + s / 4, vLo + s / 4);
                    addUV(uHi - s / 4, vLo + s / 4);
                    addUV(uLo + s / 4, vHi - s / 4);
                    addUV(uHi - s / 4, vHi - s / 4);
                    addUV(uLo + g / 2, vLo + s / 4);
                    addUV(uLo + s / 4, vLo + h / 2);
                }
        }
        addPt(LIM / 3 + wavesUsed, -LIM / 7);
        addPt(-LIM / 5, LIM / 11 + wavesUsed);
        if (cand.empty() || (ll)cand.size() > 2000) break;
        if (probesUsed + (ll)cand.size() > 20000) break;
        vector<ll> r3 = wave(cand);
        Search S2;
        S2.BND = b; S2.U = U; S2.V = V;
        S2.cMin = cMin; S2.cMin2 = cMin2; S2.cAbs = cAbs; S2.cBP = cBP;
        S2.hasMin = hasMin; S2.hasMin2 = hasMin2; S2.hasAbs = hasAbs; S2.hasBP = hasBP;
        S2.bpX = bpX; S2.bpY = bpY; S2.maxStats = maxStats;
        S2.probes3 = cand; S2.hasUnion = true;
        for (ll d : r3) S2.unionRem[d]++;
        S2.pairDists.assign((size_t)K * K, {});
        for (int i = 0; i < K; i++)
            for (int j = 0; j < K; j++) {
                ll u = U[i], v = V[j];
                if ( (((u - v) % 2) + 2) % 2 != 0 ) continue;
                ll x = (u + v) / 2, y = (u - v) / 2;
                if (x < -b || x > b || y < -b || y > b) continue;
                auto& vec = S2.pairDists[(size_t)i * K + j];
                vec.reserve(cand.size());
                for (auto& q : cand) vec.push_back(llabs(q.first - x) + llabs(q.second - y));
                sort(vec.begin(), vec.end());
            }
        S2.nodeBudget = 2000000;
        S2.solCap = 4;
        S2.assignV.assign(K, -1); S2.usedV.assign(K, 0);
        S2.dfs(0);
        if (!S2.solutions.empty()) S = S2;
        else break;
    }
    vector<int> ans = S.solutions.empty() ? vector<int>(K, 0) : S.solutions[0];
    cout << "!";
    for (int i = 0; i < K; i++) {
        ll u = U[i], v = V[ans[i]];
        cout << ' ' << (u + v) / 2 << ' ' << (u - v) / 2;
    }
    cout << endl;
    return 0;
}
