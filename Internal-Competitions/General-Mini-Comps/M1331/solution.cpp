// M1331 Resources conflict
// Alice and Bob each perform all n unit tasks in their own given
// order; the same task cannot be done by both in the same hour;
// idling is allowed; minimise the makespan.
//
// Grid view: state (i, j) = Alice has finished i tasks, Bob j.
// A diagonal step (i, j) -> (i+1, j+1) is one hour and is legal
// unless both would perform the SAME task that hour, i.e. unless
// (i+1, j+1) is a "blocker" point (posA[x], posB[x]) for some task
// x.  Axis steps cost 1 hour each.  If E is the number of axis steps
// in an optimal walk, the makespan is n + E/2 (E is always even).
//
// Exact local-cell DP (verified against the full grid DP on every
// permutation with n <= 8): keep only the cells that matter around
// each blocker b = (p, q): the point b itself, its doorstep
// (p-1, q-1), its two pass cells (p+1, q), (p, q+1), and its two
// approach cells (p-1, q), (p, q-1) (plus source and sink).  DP
// counts axis steps.  Between cells, a walk may ride for free along
// a diagonal line d = i - j up to the next cell on that line, or pay
// 1 for a single axis step onto a neighbouring line and then ride
// to the first cell there.  A blocker point itself can only be
// ENTERED through its local edges: +2 from its doorstep (step
// around it with two axis steps) or +1 from an approach cell.
// Processing cells in increasing s = i + j order settles every
// entry before the point is used.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> A(n + 1), B(n + 1);
    for (int t = 1; t <= n; t++) cin >> A[t];
    for (int t = 1; t <= n; t++) cin >> B[t];
    vector<int> posA(n + 1), posB(n + 1);
    for (int t = 1; t <= n; t++) posA[A[t]] = t;
    for (int t = 1; t <= n; t++) posB[B[t]] = t;

    auto key = [&](int i, int j) -> long long {
        return (static_cast<long long>(i) << 32) | (unsigned int)j;
    };
    vector<long long> keys;
    keys.reserve(6LL * n + 2);
    keys.push_back(key(0, 0));
    keys.push_back(key(n, n));
    for (int x = 1; x <= n; x++) {
        int p = posA[x], q = posB[x];
        const int cand[6][2] = {{p, q}, {p - 1, q - 1}, {p + 1, q},
                                {p, q + 1}, {p - 1, q}, {p, q - 1}};
        for (auto& c : cand) {
            int i = c[0], j = c[1];
            if (0 <= i && i <= n && 0 <= j && j <= n) keys.push_back(key(i, j));
        }
    }
    sort(keys.begin(), keys.end());
    keys.erase(unique(keys.begin(), keys.end()), keys.end());
    int C = (int)keys.size();
    auto idxOf = [&](int i, int j) {
        long long k = key(i, j);
        return (int)(lower_bound(keys.begin(), keys.end(), k) - keys.begin());
    };
    vector<int> ci(C), cj(C), cs(C), cd(C);
    for (int c = 0; c < C; c++) {
        ci[c] = (int)(keys[c] >> 32);
        cj[c] = (int)(keys[c] & 0xffffffffLL);
        cs[c] = ci[c] + cj[c];
        cd[c] = ci[c] - cj[c];
    }
    vector<char> isPoint(C, 0);
    vector<int> doorstepPt(C, -1);
    vector<int> appPt1(C, -1), appPt2(C, -1);
    for (int x = 1; x <= n; x++) {
        int p = posA[x], q = posB[x];
        int pt = idxOf(p, q);
        isPoint[pt] = 1;
        if (p >= 1 && q >= 1) doorstepPt[idxOf(p - 1, q - 1)] = pt;
        if (p >= 1) {
            int cell = idxOf(p - 1, q);
            if (appPt1[cell] < 0) appPt1[cell] = pt; else appPt2[cell] = pt;
        }
        if (q >= 1) {
            int cell = idxOf(p, q - 1);
            if (appPt1[cell] < 0) appPt1[cell] = pt; else appPt2[cell] = pt;
        }
    }
    // Cells sorted by (d, s): counting sort by s (stable), then by d.
    int W = 2 * n + 3;
    vector<int> cnt(W, 0);
    for (int c = 0; c < C; c++) cnt[cs[c]]++;
    vector<int> pos(W, 0);
    for (int k = 1; k < W; k++) pos[k] = pos[k - 1] + cnt[k - 1];
    vector<int> byS(C);
    for (int c = 0; c < C; c++) byS[pos[cs[c]]++] = c;   // also the DP order
    fill(cnt.begin(), cnt.end(), 0);
    for (int c = 0; c < C; c++) cnt[cd[c] + n + 1]++;
    pos[0] = 0;
    for (int k = 1; k < W; k++) pos[k] = pos[k - 1] + cnt[k - 1];
    vector<int> lineStart(W + 1, 0);
    for (int k = 0; k < W; k++) lineStart[k] = pos[k];
    lineStart[W] = C;
    vector<int> byDS(C);
    for (int id : byS) byDS[pos[cd[id] + n + 1]++] = id;
    // first cell on line d (offset d + n + 1) with s >= sMin
    // (or s > sMin when strict), returned as a cell index or -1.
    auto firstOnLine = [&](int d, int sMin, bool strict) -> int {
        int off = d + n + 1;
        int lo = lineStart[off], hi = lineStart[off + 1];
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            int s = cs[byDS[mid]];
            if (strict ? (s <= sMin) : (s < sMin)) lo = mid + 1;
            else hi = mid;
        }
        if (lo >= lineStart[off + 1]) return -1;
        return byDS[lo];
    };

    const int INF = 1e9;
    vector<int> dp(C, INF);
    dp[idxOf(0, 0)] = 0;
    int sink = idxOf(n, n);
    for (int u : byS) {
        int du = dp[u];
        if (du >= INF) continue;
        if (doorstepPt[u] >= 0) dp[doorstepPt[u]] = min(dp[doorstepPt[u]], du + 2);
        if (appPt1[u] >= 0) dp[appPt1[u]] = min(dp[appPt1[u]], du + 1);
        if (appPt2[u] >= 0) dp[appPt2[u]] = min(dp[appPt2[u]], du + 1);
        int ride = firstOnLine(cd[u], cs[u], true);
        if (ride >= 0 && !isPoint[ride]) dp[ride] = min(dp[ride], du);
        for (int sg = -1; sg <= 1; sg += 2) {
            int nd = cd[u] + sg;
            int ns = cs[u] + 1;
            int ni = (ns + nd) / 2, nj = (ns - nd) / 2;
            if (ni < 0 || ni > n || nj < 0 || nj > n) continue;
            int tgt = firstOnLine(nd, ns, false);
            if (tgt >= 0 && !isPoint[tgt]) dp[tgt] = min(dp[tgt], du + 1);
        }
    }
    cout << (n + dp[sink] / 2) << "\n";
    return 0;
}
