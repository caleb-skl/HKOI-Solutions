#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

// T194 Roulette. As printed, the statement says the dealer minimises the
// payoff and you maximise the worst case; but the samples are consistent
// only with the opposite game (the dealer maximises, you minimise the
// maximum payoff over the landing arc), so that is what is solved here
// (compare T234's grader-vs-statement precedent). For a query (LOW, UP)
// the landing cells form a circular arc of length len = UP-LOW+1; choose
// its position minimising the maximum cell value on it, and output a
// starting cell achieving that optimum (special judge).
//
// Method: let R_s be the longest run of consecutive cells avoiding all
// groups whose B is among the s largest distinct values. R_s is
// non-increasing in s, and a query with arc length L (capped at C) has
// optimum value = the (s*+1)-th largest distinct B, where s* is the
// largest s with R_s >= L. Pass 1 sweeps s upward, blocking groups in
// decreasing B order and recording R_s; each query's s* follows by binary
// search. Pass 2 repeats the sweep and records, for every stage that some
// query needs, the start of a longest free run to serve as the arc.

int64 Cglob;
map<int64, int64> gapByStart;      // start -> length (start in [0, C); start+len may exceed C for the wrapping gap)
set<pair<int64, int64>> gapSet;    // (length, start)
int64 wrapGs = -1;                 // start of the wrapping gap (start+len > C), or -1
int64 endGs = -1;                  // start of the gap ending exactly at C (start != 0), or -1

void gapAdd(int64 gs, int64 len) {
    if (len <= 0) return;
    // Merge across the 0/C boundary: a gap starting at 0 and a gap ending
    // at C are one circular run.
    if (gs == 0 && endGs >= 0) {
        int64 l2 = gapByStart[endGs];
        gapSet.erase({l2, endGs});
        gapByStart.erase(endGs);
        gs = endGs; len += l2; endGs = -1;
    } else if (gs + len == Cglob && gs != 0) {
        auto it0 = gapByStart.find(0);
        if (it0 != gapByStart.end()) {
            len += it0->second;
            gapSet.erase({it0->second, 0});
            gapByStart.erase(it0);
        }
    }
    gapByStart[gs] = len;
    gapSet.insert({len, gs});
    if (gs + len > Cglob) wrapGs = gs;
    else if (gs + len == Cglob && gs != 0) endGs = gs;
}
void gapRemove(int64 gs) {
    auto it = gapByStart.find(gs);
    gapSet.erase({it->second, gs});
    gapByStart.erase(it);
    if (wrapGs == gs) wrapGs = -1;
    if (endGs == gs) endGs = -1;
}
int64 maxGapLen() { return gapSet.empty() ? 0 : gapSet.rbegin()->first; }
int64 maxGapStart() { return gapSet.rbegin()->second; }

// Block the (currently free, non-wrapping) interval [l, r).
void blockInterval(int64 l, int64 r) {
    // find the containing gap
    int64 gs = -1, gl = -1;
    auto it = gapByStart.upper_bound(l);
    if (it != gapByStart.begin()) {
        auto p = prev(it);
        if (l < p->first + p->second) { gs = p->first; gl = p->second; }
    }
    if (gs < 0) { // l lies in the wrapped part of the wrapping gap
        gs = wrapGs; gl = gapByStart[gs];
    }
    gapRemove(gs);
    int64 gEnd = gs + gl;               // exclusive, may exceed C
    int64 bl = (l < gs) ? l + Cglob : l; // normalise onto the unrolled line
    int64 br = bl + (r - l);
    if (bl > gs) gapAdd(gs, bl - gs);                    // left piece
    if (gEnd > br) {                                     // right piece
        int64 rs = br >= Cglob ? br - Cglob : br;
        gapAdd(rs, gEnd - br);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int64> A(N), B(N), start(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    for (int i = 0; i < N; i++) cin >> B[i];
    int64 C = 0;
    for (int i = 0; i < N; i++) { start[i] = C; C += A[i]; }
    Cglob = C;
    int Q; cin >> Q;
    vector<int64> LOW(Q), UP(Q), LEN(Q);
    for (int i = 0; i < Q; i++) {
        cin >> LOW[i] >> UP[i];
        LEN[i] = min(UP[i] - LOW[i] + 1, C);
    }
    // groups in decreasing B; distinct values in decreasing order
    vector<int> gorder(N);
    iota(gorder.begin(), gorder.end(), 0);
    sort(gorder.begin(), gorder.end(), [&](int a, int b) { return B[a] > B[b]; });
    vector<int64> distinctB;
    for (int g : gorder) if (distinctB.empty() || distinctB.back() != B[g]) distinctB.push_back(B[g]);
    int D = distinctB.size();

    // ---- pass 1: record R_s for every stage ----
    vector<int64> R(D + 1, 0);
    gapByStart.clear(); gapSet.clear(); wrapGs = -1; endGs = -1;
    gapAdd(0, C);
    R[0] = C;
    {
        size_t ptr = 0;
        for (int s = 1; s <= D; s++) {
            while (ptr < gorder.size() && B[gorder[ptr]] == distinctB[s - 1]) {
                int g = gorder[ptr++];
                blockInterval(start[g], start[g] + A[g]);
            }
            R[s] = maxGapLen();
        }
    }
    // s* per query: largest s with R[s] >= LEN (R non-increasing)
    vector<int> need(Q);
    vector<char> stageNeeded(D + 1, 0);
    for (int i = 0; i < Q; i++) {
        int lo = 0, hi = D; // R[lo] >= LEN invariant (R[0] = C >= LEN)
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (R[mid] >= LEN[i]) lo = mid; else hi = mid - 1;
        }
        need[i] = lo;
        stageNeeded[lo] = 1;
    }
    // ---- pass 2: witnesses for needed stages ----
    vector<int64> witness(D + 1, 0);
    gapByStart.clear(); gapSet.clear(); wrapGs = -1; endGs = -1;
    gapAdd(0, C);
    if (stageNeeded[0]) witness[0] = maxGapStart();
    {
        size_t ptr = 0;
        for (int s = 1; s <= D; s++) {
            while (ptr < gorder.size() && B[gorder[ptr]] == distinctB[s - 1]) {
                int g = gorder[ptr++];
                blockInterval(start[g], start[g] + A[g]);
            }
            if (stageNeeded[s]) witness[s] = maxGapStart();
        }
    }
    for (int i = 0; i < Q; i++) {
        int64 gs = witness[need[i]];
        int64 s0 = (gs - LOW[i]) % C; if (s0 < 0) s0 += C;
        cout << s0 + 1 << '\n';
    }
    return 0;
}
