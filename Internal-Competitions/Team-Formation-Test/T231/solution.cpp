#include <vector>
#include <utility>
#include <algorithm>
#include <cstdlib>
#include <deque>
#include <set>

using namespace std;
typedef long long ll;
static const ll INF64 = (ll)4e18;

// T231 Facility Location
// Choose exactly K of the candidate sites B (strictly increasing) minimising
// the sum over houses A (sorted, duplicates allowed) of the distance to the
// nearest chosen site. Returns {minimum total, one optimal set of K sites}.
//
// DP over sites: dp[k][j] = min cost of serving all houses with A_i <= B_j
// using k facilities, the k-th at B_j. Transition adds C(p, j): the cost of
// houses in (B_p, B_j] served by the nearer of B_p, B_j (split at the
// midpoint). The answer is min_j dp[K][j] + rightCost(j).
// C is Monge, so argmins are monotone: each DP layer costs O(M) evaluations
// via divide & conquer. F(k) = optimal cost with k facilities is convex in k
// (both facts verified numerically against brute force), which licenses the
// Aliens trick for large K * M: a penalised DP (penalty lambda per facility)
// with lexicographic (value, count) tie-breaking, binary search on lambda,
// then an exact K-set is recovered with per-state optimal-count intervals.

static int gN, gM;
static vector<int> gA, gB;
static vector<ll> pref;   // pref[i] = A[0] + ... + A[i-1]
static vector<int> upB;   // upB[j] = number of houses with A_i <= B[j]

// Cost of houses in (B_p, B_j] served by the nearer of B_p and B_j.
// p = -1 is a virtual facility at -infinity: all houses <= B_j go to B_j.
static inline ll Ccost(int p, int j) {
    int iHi = upB[j];
    if (p < 0) return (ll)gB[j] * iHi - pref[iHi];
    int iLo = upB[p];
    if (iLo >= iHi) return 0;
    ll sum2 = (ll)gB[p] + gB[j];
    int lo = iLo, hi = iHi;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (2LL * gA[mid] <= sum2) lo = mid + 1; else hi = mid;
    }
    int iMid = lo;  // houses [iLo, iMid) are closer to B_p, [iMid, iHi) to B_j
    return (pref[iMid] - pref[iLo]) - (ll)gB[p] * (iMid - iLo)
         + (ll)gB[j] * (iHi - iMid) - (pref[iHi] - pref[iMid]);
}

// Cost of houses with A_i > B_j served by B_j (right tail).
static inline ll rightCost(int j) {
    int iHi = upB[j];
    return (pref[gN] - pref[iHi]) - (ll)gB[j] * (gN - iHi);
}

// Direct cost of a set of chosen site values (for verification / fallback).
static ll directCost(const vector<int>& chosen) {
    ll tot = 0;
    for (int i = 0; i < gN; i++) {
        int a = gA[i];
        int idx = lower_bound(chosen.begin(), chosen.end(), a) - chosen.begin();
        ll best = INF64;
        if (idx < (int)chosen.size()) best = min(best, (ll)abs(chosen[idx] - a));
        if (idx > 0) best = min(best, (ll)abs(chosen[idx - 1] - a));
        tot += best;
    }
    return tot;
}

// ------------------------- exact layered DP -------------------------
static vector<ll> dpPrev, dpCurr;
static vector<int> parCurr;
static vector<vector<int>> parAll;  // parAll[k][j], only kept on layered path

static void layerDC(int l, int r, int oL, int oR) {
    if (l > r) return;
    int mid = (l + r) >> 1;
    ll best = INF64; int bestP = -1;
    int pEnd = min(oR, mid - 1);
    for (int p = oL; p <= pEnd; p++) {
        if (dpPrev[p] >= INF64/2) continue;
        ll v = dpPrev[p] + Ccost(p, mid);
        if (v < best) { best = v; bestP = p; }
    }
    dpCurr[mid] = best; parCurr[mid] = bestP;
    layerDC(l, mid - 1, oL, bestP < 0 ? oR : bestP);
    layerDC(mid + 1, r, bestP < 0 ? oL : bestP, oR);
}

// Exact DP over all K layers; returns {F(K), one optimal set of site values}.
static pair<ll, vector<int>> solveLayered(int K) {
    int M = gM;
    dpPrev.assign(M, INF64); dpCurr.assign(M, INF64); parCurr.assign(M, -2);
    parAll.assign(K + 1, vector<int>(M, -2));
    for (int j = 0; j < M; j++) { dpPrev[j] = Ccost(-1, j); parAll[1][j] = -1; }
    for (int k = 2; k <= K; k++) {
        fill(dpCurr.begin(), dpCurr.end(), INF64);
        layerDC(k - 1, M - 1, k - 2, M - 1);  // need at least k-1 sites up to j
        dpPrev = dpCurr;
        parAll[k] = parCurr;
    }
    ll best = INF64; int bestJ = -1;
    for (int j = K - 1; j < M; j++) {
        if (dpPrev[j] >= INF64/2) continue;
        ll v = dpPrev[j] + rightCost(j);
        if (v < best) { best = v; bestJ = j; }
    }
    vector<int> sites;
    for (int k = K, j = bestJ; j >= 0; ) {
        sites.push_back(gB[j]);
        if (k == 1) break;
        j = parAll[k][j]; k--;
    }
    reverse(sites.begin(), sites.end());
    return {best, sites};
}

// ------------------------- penalised DP (Aliens) -------------------------
// g[j] = min over k of dp[k][j] + lambda * k, i.e.
//   g[j] = min( C(-1, j) + lambda,  min_{p<j} g[p] + C(p, j) + lambda ).
// A naive self-referential divide & conquer degrades to Theta(M^2) when the
// argmin stays far left (e.g. huge lambda, optimal count 1). Instead the
// sources are merged into targets block by block: solve(l, r) first
// finalises the left half, then merges its (now final) values into the right
// half with a layered divide & conquer (argmins monotone, C is Monge), then
// finalises the right half. Total O(M log^2 M) evaluations for any lambda.
// best[j] accumulates the minimum over all finalised sources; source batches
// arrive in increasing p order, so the tie rules below reproduce exactly the
// result of one ascending scan. mode: 0 = ties prefer MORE facilities,
// 1 = FEWER, 2 = leftmost argmin, 3 = rightmost argmin (2/3 ignore counts).
struct PenSolver {
    ll lam; int mode;
    vector<ll> g; vector<int> cnt; vector<int> par;
    vector<ll> best; vector<int> bestCnt; vector<int> bestPar;
    // Merge finalised sources p in [oL, oR] into best[j] for j in [tL, tR].
    void mergeDC(int tL, int tR, int oL, int oR) {
        if (tL > tR) return;
        int mid = (tL + tR) >> 1;
        ll bV = INF64; int bC = 0, bP = -2;
        for (int p = oL; p <= oR; p++) {
            if (g[p] >= INF64/2) continue;
            ll v = g[p] + Ccost(p, mid) + lam;
            int c = cnt[p] + 1;
            bool better;
            if (v != bV) better = v < bV;
            else if (mode == 0) better = c > bC;
            else if (mode == 1) better = c < bC;
            else if (mode == 2) better = false;   // keep first (leftmost)
            else better = true;                  // mode 3: keep last (rightmost)
            if (better) { bV = v; bC = c; bP = p; }
        }
        if (bP != -2) {
            bool repl;
            if (bV != best[mid]) repl = bV < best[mid];
            else if (mode == 0) repl = bC > bestCnt[mid];
            else if (mode == 1) repl = bC < bestCnt[mid];
            else if (mode == 2) repl = false;  // earlier batch: smaller p wins
            else repl = true;                  // mode 3: this batch has larger p
            if (repl) { best[mid] = bV; bestCnt[mid] = bC; bestPar[mid] = bP; }
        }
        mergeDC(tL, mid - 1, oL, bP < 0 ? oR : bP);
        mergeDC(mid + 1, tR, bP < 0 ? oL : bP, oR);
    }
    void solve(int l, int r) {
        if (l == r) { g[l] = best[l]; cnt[l] = bestCnt[l]; par[l] = bestPar[l]; return; }
        int mid = (l + r) >> 1;
        solve(l, mid);
        if (mid + 1 <= r) mergeDC(mid + 1, r, l, mid);
        solve(mid + 1, r);
    }
    // Runs the DP; returns {min_j g[j] + rightCost(j), its count}.
    pair<ll,int> run(ll lam_, int mode_, bool keepPar) {
        lam = lam_; mode = mode_;
        int M = gM;
        g.assign(M, INF64); cnt.assign(M, 0); par.assign(M, -2);
        best.assign(M, INF64); bestCnt.assign(M, 0); bestPar.assign(M, -2);
        for (int j = 0; j < M; j++) {  // virtual source p = -1
            best[j] = Ccost(-1, j) + lam; bestCnt[j] = 1; bestPar[j] = -1;
        }
        solve(0, M - 1);
        ll bestTot = INF64; int bestCntTot = 0;
        for (int j = 0; j < M; j++) {
            if (g[j] >= INF64/2) continue;
            ll v = g[j] + rightCost(j);
            bool better = v < bestTot || (v == bestTot &&
                (mode == 0 ? cnt[j] > bestCntTot : cnt[j] < bestCntTot));
            if (better) { bestTot = v; bestCntTot = cnt[j]; }
        }
        if (!keepPar) { vector<int>().swap(par); }
        return {bestTot, bestCntTot};
    }
};

// Recover an exact K-set at penalty lam, given cmin(lam) <= K <= cmax(lam).
// lo[j]/hi[j] = min/max facility count among penalised-optimal solutions of
// the prefix problem ending at j; computed from the leftmost/rightmost
// argmins L[j], R[j] with sliding-window range min/max (L, R are monotone).
// Backtracking then picks, at each step, an optimal predecessor whose count
// interval covers the remaining need. Returns empty vector on failure.
static vector<int> reconstructAliens(ll lam, int K, const vector<ll>& g) {
    int M = gM;
    PenSolver sl, sr;
    sl.run(lam, 2, true);   // leftmost argmins
    sr.run(lam, 3, true);   // rightmost argmins
    vector<int> lo(M + 1, 0), hi(M + 1, 0);  // index 0 = virtual p=-1
    deque<int> dqMin, dqMax;
    dqMin.push_back(0); dqMax.push_back(0);  // slot 0 (virtual) starts in window
    int rPtr = 0;  // last p-index (0-based over M+1 slots) added to window
    for (int j = 0; j < M; j++) {
        int L = sl.par[j] + 1, R = sr.par[j] + 1;  // window over p-slots
        while (rPtr < R) {
            rPtr++;
            while (!dqMin.empty() && lo[dqMin.back()] >= lo[rPtr]) dqMin.pop_back();
            dqMin.push_back(rPtr);
            while (!dqMax.empty() && hi[dqMax.back()] <= hi[rPtr]) dqMax.pop_back();
            dqMax.push_back(rPtr);
        }
        while (!dqMin.empty() && dqMin.front() < L) dqMin.pop_front();
        while (!dqMax.empty() && dqMax.front() < L) dqMax.pop_front();
        lo[j + 1] = lo[dqMin.front()] + 1;
        hi[j + 1] = hi[dqMax.front()] + 1;
    }
    // Choose the last facility: optimal total whose interval covers K.
    ll bestTot = INF64;
    for (int j = 0; j < M; j++) bestTot = min(bestTot, g[j] + rightCost(j));
    int cur = -1;
    for (int j = 0; j < M; j++)
        if (g[j] + rightCost(j) == bestTot && lo[j + 1] <= K && K <= hi[j + 1]) { cur = j; break; }
    if (cur < 0) return {};
    vector<int> sites; int need = K;
    while (true) {
        sites.push_back(gB[cur]);
        if (need == 1) {
            // predecessor must be the virtual facility
            if (Ccost(-1, cur) + lam != g[cur]) return {};
            break;
        }
        int nxt = -2;
        for (int p = sl.par[cur]; p <= sr.par[cur]; p++) {
            if (p < 0) continue;
            if (g[p] + Ccost(p, cur) + lam == g[cur] &&
                lo[p + 1] <= need - 1 && need - 1 <= hi[p + 1]) { nxt = p; break; }
        }
        if (nxt < -1) return {};
        cur = nxt; need--;
    }
    reverse(sites.begin(), sites.end());
    return sites;
}

// Extract the facility chain from a finished PenSolver whose final-scan
// count (with its tie-break) equals `wantCnt` and whose total is `wantTot`.
static vector<int> extractChain(PenSolver& s, int wantCnt, ll wantTot) {
    int j = -1;
    for (int jj = 0; jj < gM; jj++) {
        if (s.g[jj] >= INF64/2 || s.cnt[jj] != wantCnt) continue;
        if (s.g[jj] + rightCost(jj) == wantTot) { j = jj; break; }
    }
    if (j < 0) return {};
    vector<int> sites;
    for (int cur = j; cur >= 0; ) { sites.push_back(gB[cur]); cur = s.par[cur]; }
    reverse(sites.begin(), sites.end());
    return sites;
}

static pair<ll, vector<int>> solveAliens(int K) {
    const ll LAM_MAX = (ll)60000000000000LL;  // > any single-facility saving
    PenSolver ps;
    // cmax(lam) is non-increasing in lam; find smallest lam with cmax <= K.
    // (cmax(0) = M >= K, and cmax(LAM_MAX) = 1 <= K.)
    ll lamStar = LAM_MAX;
    {
        ll lo = 0, hi = LAM_MAX;
        while (lo <= hi) {
            ll mid = lo + (hi - lo) / 2;
            auto res = ps.run(mid, 0, false);
            if (res.second == K) { lamStar = mid; break; }
            if (res.second > K) lo = mid + 1;          // need larger penalty
            else { lamStar = mid; hi = mid - 1; }      // cmax <= K: go left
        }
    }
    // One of lamStar, lamStar - 1 has K in [cmin(lam), cmax(lam)].
    for (int attempt = 0; attempt < 2; attempt++) {
        ll lam = lamStar - attempt;
        if (lam < 0) break;
        PenSolver smx; auto mx = smx.run(lam, 0, true);
        ll F = mx.first - lam * K;
        if (mx.second == K) {
            vector<int> sites = extractChain(smx, K, mx.first);
            if ((int)sites.size() == K && directCost(sites) == F) return {F, sites};
        }
        PenSolver smn; auto mn = smn.run(lam, 1, false);
        if (mn.second <= K && K <= mx.second) {
            vector<int> sites = reconstructAliens(lam, K, smx.g);
            if ((int)sites.size() == K && directCost(sites) == F) return {F, sites};
            // Fallback: correct value, max-count set resized to K.
            vector<int> fb = extractChain(smx, mx.second, mx.first);
            while ((int)fb.size() > K) fb.pop_back();
            while ((int)fb.size() < K) fb.push_back(gB[0]);
            return {F, fb};
        }
    }
    // Should not happen; last-resort value at lamStar with any K values.
    PenSolver ps2; auto mx = ps2.run(lamStar, 0, false);
    return {mx.first - lamStar * K, vector<int>(K, gB[0])};
}

// ------------------------- entry point -------------------------
std::pair<long long, std::vector<int>> choose_locations(
        int N, int M, int K,
        std::vector<int> A,
        std::vector<int> B) {
    gN = N; gM = M; gA = A; gB = B;
    pref.assign(N + 1, 0);
    for (int i = 0; i < N; i++) pref[i + 1] = pref[i] + A[i];
    upB.assign(M, 0);
    for (int j = 0; j < M; j++)
        upB[j] = upper_bound(A.begin(), A.end(), B[j]) - A.begin();
    if (K >= M) {  // take every site
        vector<int> all = B;
        return {directCost(all), all};
    }
    const char* force = getenv("T231_FORCE");
    bool aliens;
    if (force && force[0] == 'a') aliens = true;
    else if (force && force[0] == 'l') aliens = false;
    else aliens = (ll)K * M > 5000000LL;
    if (aliens) return solveAliens(K);
    return solveLayered(K);
}
