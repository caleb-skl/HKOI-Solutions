#include <bits/stdc++.h>
using namespace std;

// M2411 Mirror Horror II. Persons sit at cells (even, even) in
// 1-based terms. Looking in one direction, the nearest object is at
// distance 1 (a mirror block -> that direction is unusable) or at
// distance 2 (the adjacent person in that row/column), or there is
// no object at all (the ray leaves the grid through '.' cells ->
// a free "exit" direction). Persons block views completely, so only
// adjacent persons interact: choosing directions is exactly the
// problem of giving every person one allowed choice (an exit, or
// pointing at an adjacent person) such that nobody points along the
// same adjacency as the person pointed at. Solved greedily: exits
// and pointing at an already-decided person are always safe; a
// person with a single remaining option is forced; otherwise every
// undecided person has >= 2 options among undecided persons, which
// (the option graph being undirected) contains a cycle, and a cycle
// is oriented consistently. A person left with no option proves
// impossibility (a tree component without an exit cannot work: it
// has fewer adjacencies than persons).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    int R = 2 * N + 1, C = 2 * M + 1;
    vector<string> g(R);
    for (int i = 0; i < R; i++) cin >> g[i];
    auto pid = [&](int i, int j) { return i * M + j; };
    int P = N * M;
    const int DR[4] = {-1, 1, 0, 0};
    const int DC[4] = {0, 0, -1, 1};
    const char DCH[4] = {'^', 'v', '<', '>'};
    vector<array<int, 4>> edgeOpt(P); // mutable availability: neighbour id, -2 = no edge, -1 = blocked
    vector<array<int, 4>> origNb(P);  // immutable: neighbour id per direction, -2 = none
    vector<array<int, 4>> exitOpt(P);
    vector<int> fixedDir(P, -1);
    for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) {
        int r = 2 * i + 1, c = 2 * j + 1;
        int id = pid(i, j);
        edgeOpt[id] = {-2, -2, -2, -2};
        origNb[id] = {-2, -2, -2, -2};
        exitOpt[id] = {0, 0, 0, 0};
        char ch = g[r][c];
        if (ch != '?') for (int d = 0; d < 4; d++) if (DCH[d] == ch) fixedDir[id] = d;
        for (int d = 0; d < 4; d++) {
            int r1 = r + DR[d], c1 = c + DC[d];
            if (g[r1][c1] == 'M') continue; // mirror at distance 1: forbidden
            int r2 = r + 2 * DR[d], c2 = c + 2 * DC[d];
            if (r2 < 0 || r2 >= R || c2 < 0 || c2 >= C) exitOpt[id][d] = 1;
            else { edgeOpt[id][d] = pid(i + DR[d], j + DC[d]); origNb[id][d] = edgeOpt[id][d]; }
        }
    }
    vector<int> assignDir(P, -1), assignNb(P, -2);
    vector<char> assigned(P, 0);
    // Assign v direction d. Returns false on a mutual-facing conflict.
    function<bool(int, int)> do_assign = [&](int v, int d) -> bool {
        int w = origNb[v][d];
        assigned[v] = 1;
        assignDir[v] = d;
        assignNb[v] = w; // >= 0: points at w; -2: exit direction
        if (w >= 0) {
            if (assigned[w] && assignNb[w] == v) return false; // mutual
            if (!assigned[w]) {
                for (int dd = 0; dd < 4; dd++) if (edgeOpt[w][dd] == v) edgeOpt[w][dd] = -1;
            }
        }
        return true;
    };
    queue<int> qq;
    vector<char> inq(P, 0);
    auto push = [&](int v) { if (!assigned[v] && !inq[v]) { inq[v] = 1; qq.push(v); } };
    // fixed persons first
    for (int v = 0; v < P; v++) if (fixedDir[v] >= 0) {
        int d = fixedDir[v];
        if (!exitOpt[v][d] && origNb[v][d] == -2) { cout << "Impossible\n"; return 0; } // faces a mirror
        if (!do_assign(v, d)) { cout << "Impossible\n"; return 0; }
    }
    for (int v = 0; v < P; v++) if (!assigned[v]) push(v);
    vector<int> seen(P, 0);
    int seenToken = 1;
    while (true) {
        while (!qq.empty()) {
            int v = qq.front(); qq.pop(); inq[v] = 0;
            if (assigned[v]) continue;
            int nOpt = 0, onlyDir = -1, safeDir = -1;
            for (int d = 0; d < 4; d++) {
                if (exitOpt[v][d]) { nOpt++; onlyDir = d; safeDir = d; }
                else if (edgeOpt[v][d] >= 0) {
                    nOpt++; onlyDir = d;
                    if (assigned[edgeOpt[v][d]]) safeDir = d;
                }
            }
            if (nOpt == 0) { cout << "Impossible\n"; return 0; }
            int chosen = (safeDir >= 0) ? safeDir : (nOpt == 1 ? onlyDir : -1);
            if (chosen >= 0) {
                int w = edgeOpt[v][chosen];
                do_assign(v, chosen);
                if (w >= 0) push(w);
                // neighbours of v may have gained an assigned target
                int vi = v / M, vj = v % M;
                for (int d = 0; d < 4; d++) {
                    int ni = vi + DR[d], nj = vj + DC[d];
                    if (ni >= 0 && ni < N && nj >= 0 && nj < M) push(pid(ni, nj));
                }
            }
        }
        int start = -1;
        for (int v = 0; v < P; v++) if (!assigned[v]) { start = v; break; }
        if (start < 0) break;
        // Parent-avoiding walk among unassigned persons (grid graph is
        // bipartite, so the first repeated vertex closes a genuine
        // cycle of length >= 4).
        vector<int> path;
        ++seenToken;
        int cur = start, prev = -1;
        int cycStart = -1;
        while (true) {
            if (seen[cur] == seenToken) {
                for (int t = 0; t < (int)path.size(); t++) if (path[t] == cur) { cycStart = t; break; }
                break;
            }
            seen[cur] = seenToken;
            path.push_back(cur);
            int nxt = -1;
            for (int d = 0; d < 4; d++) {
                int w = edgeOpt[cur][d];
                if (w >= 0 && !assigned[w] && w != prev) { nxt = w; break; }
            }
            if (nxt < 0) { cout << "Impossible\n"; return 0; }
            prev = cur;
            cur = nxt;
        }
        int cycLen = (int)path.size() - cycStart;
        for (int t = 0; t < cycLen; t++) {
            int v = path[cycStart + t];
            int w = path[cycStart + (t + 1) % cycLen];
            int d = -1;
            for (int dd = 0; dd < 4; dd++) if (origNb[v][dd] == w) d = dd;
            do_assign(v, d);
        }
        for (int v : path) {
            int vi = v / M, vj = v % M;
            for (int d = 0; d < 4; d++) {
                int ni = vi + DR[d], nj = vj + DC[d];
                if (ni >= 0 && ni < N && nj >= 0 && nj < M) push(pid(ni, nj));
            }
            push(v);
        }
    }
    cout << "Possible\n";
    for (int i = 0; i < N; i++) for (int j = 0; j < M; j++)
        g[2 * i + 1][2 * j + 1] = DCH[assignDir[pid(i, j)]];
    for (auto &row : g) cout << row << "\n";
    return 0;
}
