// M0911 Theseus and the Minotaur
// BFS over states (Theseus cell, Minotaur cell).  Each turn
// Theseus steps one cell (L/R/U/D; stepping out of the maze
// through an unwalled boundary side escapes and ends the turn
// sequence), then the Minotaur makes two greedy steps: for each
// step it takes a horizontal step towards Theseus if one is
// possible, else a vertical step towards Theseus if one is
// possible, else it stays (in which case the second step also
// fails, as nothing has changed).  A move is blocked when the
// current cell has a wall on that side or the target cell has
// one on the opposite side (the wall bits are 8 = top, 4 =
// right, 2 = bottom, 1 = left).  Theseus is caught if he steps
// onto the Minotaur's cell or the Minotaur steps onto his.
// The statement does not say what to print when escape is
// impossible; this solution prints -1.  Staying in place is not
// used: the output alphabet has no symbol for it.
// Input order traps: the first line is N M (columns, then
// rows); the Minotaur's coordinates come before Theseus's.
// Memory: dist (int32) + the move taken (int8) per state; the
// parent state is recovered during reconstruction because the
// Minotaur's previous cell lies within two steps of its
// current one and the transition is deterministic.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<int>> wall(M, vector<int>(N));
    for (int r = 0; r < M; r++)
        for (int c = 0; c < N; c++) cin >> wall[r][c];
    int Rm, Cm, Rt, Ct;
    cin >> Rm >> Cm;
    cin >> Rt >> Ct;
    Rm--; Cm--; Rt--; Ct--;
    // directions: 0 = U, 1 = D, 2 = L, 3 = R
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    const int bit[4] = {8, 2, 1, 4};
    const int obit[4] = {2, 8, 4, 1};
    const char dch[4] = {'U', 'D', 'L', 'R'};
    auto inside = [&](int r, int c) { return 0 <= r && r < M && 0 <= c && c < N; };
    function<bool(int, int, int)> canMove = [&](int r, int c, int d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (!inside(nr, nc)) return false;
        if (wall[r][c] & bit[d]) return false;
        if (wall[nr][nc] & obit[d]) return false;
        return true;
    };
    // one greedy Minotaur step from (r, c) towards (tr, tc)
    auto minoStep = [&](int r, int c, int tr, int tc) -> pair<int, int> {
        if (c < tc && canMove(r, c, 3)) return {r, c + 1};
        if (c > tc && canMove(r, c, 2)) return {r, c - 1};
        if (r < tr && canMove(r, c, 1)) return {r + 1, c};
        if (r > tr && canMove(r, c, 0)) return {r - 1, c};
        return {r, c};
    };
    int cells = M * N;
    auto tid = [&](int r, int c) { return r * N + c; };
    int S = cells * cells;
    vector<int> dist(S, -1);
    vector<signed char> pmove(S, -1);
    queue<int> q;
    int start = tid(Rt, Ct) * cells + tid(Rm, Cm);
    dist[start] = 0;
    q.push(start);
    int goalState = -1, goalMove = -1;
    while (!q.empty() && goalState < 0) {
        int cur = q.front(); q.pop();
        int t = cur / cells, m = cur % cells;
        int tr = t / N, tc = t % N, mr = m / N, mc = m % N;
        int dcur = dist[cur];
        for (int d = 0; d < 4; d++) {
            int nr = tr + dr[d], nc = tc + dc[d];
            if (!inside(nr, nc)) {
                // escape attempt: the boundary side must be unwalled
                if (!(wall[tr][tc] & bit[d])) { goalState = cur; goalMove = d; break; }
                continue;
            }
            if (!canMove(tr, tc, d)) continue;
            if (nr == mr && nc == mc) continue; // steps onto the Minotaur
            // Minotaur's two steps
            auto m1 = minoStep(mr, mc, nr, nc);
            if (m1.first == nr && m1.second == nc) continue; // caught
            auto m2 = minoStep(m1.first, m1.second, nr, nc);
            if (m2.first == nr && m2.second == nc) continue; // caught
            int nid = tid(nr, nc) * cells + tid(m2.first, m2.second);
            if (dist[nid] < 0) {
                dist[nid] = dcur + 1;
                pmove[nid] = (signed char)d;
                q.push(nid);
            }
        }
    }
    if (goalState < 0) {
        cout << -1 << "\n";
        return 0;
    }
    // Reconstruct: walk back from goalState to start.
    vector<int> moves;
    moves.push_back(goalMove);
    int cur = goalState;
    while (cur != start) {
        int d = pmove[cur];
        moves.push_back(d);
        int t = cur / cells, m = cur % cells;
        int tr = t / N, tc = t % N, mr = m / N, mc = m % N;
        int pr = tr - dr[d], pc = tc - dc[d]; // Theseus's previous cell
        // find the Minotaur's previous cell: within two steps of (mr, mc),
        // at distance dist[cur] - 1, whose greedy turn ends at (mr, mc)
        int prevState = -1;
        for (int r = 0; r < M && prevState < 0; r++) {
            for (int c = 0; c < N; c++) {
                if (abs(r - mr) + abs(c - mc) > 2) continue;
                int cand = tid(pr, pc) * cells + tid(r, c);
                if (dist[cand] != dist[cur] - 1) continue;
                auto m1 = minoStep(r, c, tr, tc);
                auto m2 = minoStep(m1.first, m1.second, tr, tc);
                if (m2.first == mr && m2.second == mc) { prevState = cand; break; }
            }
        }
        cur = prevState;
    }
    reverse(moves.begin(), moves.end());
    cout << moves.size() << "\n";
    for (size_t i = 0; i < moves.size(); i++) {
        if (i) cout << ' ';
        cout << dch[(int)moves[i]];
    }
    cout << "\n";
    return 0;
}
