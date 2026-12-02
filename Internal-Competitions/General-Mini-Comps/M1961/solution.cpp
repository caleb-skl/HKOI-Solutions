// M1961 Lighthouse
// The illuminated set at phase r is one of 8 patterns of (up to) 5 offsets.
// A candidate is a (position, start-offset s) pair; a detectLight call at
// global index c tests, for candidate (x, y, s), whether the queried point
// minus (x, y) lies in pattern (s + c) mod 8.
//
// Strategy: for N <= 10, maintain the full candidate set of (position,
// start-offset) pairs and always query the point that minimises the
// expected remaining candidates (sum of squares of the two outcome
// counts) -- verified exhaustively to finish within the 500-call cap for
// every position and start offset at N = 10.  For N > 10 the candidate
// set is too large to enumerate (and no strategy can guarantee success
// within 500 calls: a false answer eliminates at most 40 candidates),
// so probe points of a 3x3 lattice (whose translates cover every
// position's signature neighbourhood) are tested in 8-call blocks,
// centre-out; a hit leaves only a handful of candidates, finished off
// by the same greedy rule.
#ifndef __cplusplus
#include <stdbool.h>
#else
extern "C" {
#endif
    bool detectLight(int x, int y);
    void report(int x, int y);
    void investigation(int N);
#ifdef __cplusplus
}
#endif

#include <bits/stdc++.h>
using namespace std;

// Distinct illuminated offsets per phase r (the table lists 5 entries per
// row, but rows 2, 4, 6 repeat one point, leaving 4 distinct offsets).
static const int PAT[8][5][2] = {
    {{0,0},{-1,0},{0,1},{-1,1},{-2,1}},
    {{1,0},{0,0},{1,1},{0,1},{0,2}},
    {{1,1},{1,0},{2,1},{1,2},{0,0}},
    {{0,1},{1,1},{0,2},{1,2},{0,3}},
    {{0,1},{0,0},{-1,1},{-1,2},{0,0}},
    {{-1,1},{0,1},{-1,2},{0,2},{-1,3}},
    {{-1,0},{-1,1},{-2,0},{-1,2},{0,0}},
    {{0,0},{-1,0},{0,1},{-1,1},{0,2}},
};
static const int PATN[8] = {5, 5, 4, 5, 4, 5, 4, 5};

static int callsMade = 0;
static int gN = 0;
static bool det(int x, int y) {
    callsMade++;
    return detectLight(x, y);
}
static bool inPattern(int r, int dx, int dy) {
    for (int i = 0; i < PATN[r]; i++)
        if (PAT[r][i][0] == dx && PAT[r][i][1] == dy) return true;
    return false;
}

struct Cand { int x, y, s; };

// Greedy disambiguation over an explicit candidate set.  Reports the
// position once all remaining candidates agree on it.
static void greedySolve(vector<Cand> cand) {
    while (true) {
        bool same = true;
        for (auto& c : cand) if (c.x != cand[0].x || c.y != cand[0].y) { same = false; break; }
        if (same || cand.size() == 1) { report(cand[0].x, cand[0].y); return; }
        if (callsMade >= 490) { report(cand[0].x, cand[0].y); return; }
        unordered_map<long long, int> trueCnt;
        trueCnt.reserve(cand.size() * 4);
        for (auto& c : cand) {
            int r = (c.s + callsMade) % 8;
            for (int i = 0; i < PATN[r]; i++) {
                int qx = c.x + PAT[r][i][0], qy = c.y + PAT[r][i][1];
                // the grader rejects queries outside [-N, N]^2
                if (qx < -gN || qx > gN || qy < -gN || qy > gN) continue;
                trueCnt[((long long)(qx + 40000) << 32) | (unsigned int)(qy + 40000)]++;
            }
        }
        long long C = cand.size();
        long long bestScore = -1;
        int bestQx = cand[0].x, bestQy = cand[0].y;
        for (auto& kv : trueCnt) {
            long long t = kv.second;
            long long score = t * t + (C - t) * (C - t);
            if (bestScore < 0 || score < bestScore) {
                bestScore = score;
                bestQx = (int)(kv.first >> 32) - 40000;
                bestQy = (int)(kv.first & 0xffffffffLL) - 40000;
            }
        }
        int callIdx = callsMade;
        bool res = det(bestQx, bestQy);
        vector<Cand> next;
        next.reserve(cand.size());
        for (auto& c : cand) {
            int r = (c.s + callIdx) % 8;
            bool pred = inPattern(r, bestQx - c.x, bestQy - c.y);
            if (pred == res) next.push_back(c);
        }
        cand.swap(next);
    }
}

void investigation(int N) {
    callsMade = 0;
    gN = N;
    if (N <= 10) {
        vector<Cand> cand;
        for (int x = -N; x <= N; x++)
            for (int y = -N; y <= N; y++)
                for (int s = 0; s < 8; s++)
                    cand.push_back({x, y, s});
        greedySolve(cand);
        return;
    }
    // Large N: 8-call signature probes on a 3x3 lattice, centre-out.
    // The union U of all patterns represents every residue class modulo
    // (3, 3), so for every position some lattice point P has P - pos in U,
    // and an 8-call block at P (one per phase) is guaranteed to detect it.
    // Extra probe columns/rows at the border keep that true inside the
    // square.  Full coverage still needs far more than 500 calls for
    // large N, so probes run centre-out within the call budget.
    struct Pt { int x, y; };
    vector<Pt> probes;
    {
        vector<int> pxs, pys;
        for (int px = -N; px <= N; px += 3) pxs.push_back(px);
        if (pxs.back() != N) pxs.push_back(N);
        if (pxs.back() != N - 1) pxs.push_back(N - 1);
        for (int py = -N; py <= N; py += 3) pys.push_back(py);
        if (pys.back() != N) pys.push_back(N);
        if (pys.back() != N - 1) pys.push_back(N - 1);
        for (int px : pxs) for (int py : pys)
            probes.push_back({px, py});
        sort(probes.begin(), probes.end(), [](const Pt& a, const Pt& b) {
            return a.x != b.x ? a.x < b.x : a.y < b.y;
        });
        probes.erase(unique(probes.begin(), probes.end(), [](const Pt& a, const Pt& b) {
            return a.x == b.x && a.y == b.y;
        }), probes.end());
    }
    sort(probes.begin(), probes.end(), [](const Pt& a, const Pt& b) {
        int da = max(abs(a.x), abs(a.y)), db = max(abs(b.x), abs(b.y));
        return da < db;
    });
    // distinct offsets of U
    static const int U[14][2] = {{0,0},{-1,0},{1,0},{0,1},{-1,1},{1,1},{-2,1},{0,2},{2,1},{1,2},{0,3},{-1,2},{-2,0},{-1,3}};
    for (auto& P : probes) {
        if (callsMade > 490 - 8) break;
        int blockStart = callsMade;
        bool resp[8];
        int m = 0;
        bool hit = false;
        for (int j = 0; j < 8; j++) {
            resp[j] = det(P.x, P.y);
            m++;
            if (resp[j]) { hit = true; break; }
        }
        if (!hit) continue;
        // candidates consistent with this block's responses
        vector<Cand> cand;
        for (auto& d : U) {
            for (int s = 0; s < 8; s++) {
                bool ok = true;
                for (int j = 0; j < m; j++) {
                    int r = (s + blockStart + j) % 8;
                    bool pred = inPattern(r, d[0], d[1]);
                    if (pred != resp[j]) { ok = false; break; }
                }
                if (ok) cand.push_back({P.x - d[0], P.y - d[1], s});
            }
        }
        if (!cand.empty()) { greedySolve(cand); return; }
    }
    // Budget exhausted without a hit (possible only for large N, where
    // full coverage needs more than 500 calls): report the centre.
    report(0, 0);
}
