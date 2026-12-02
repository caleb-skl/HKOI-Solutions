// M1634 AlphaTTT
// Interactive tic-tac-toe in four variants: 3x3, 4x4, 3x3x3, 4x4x4.
// We move first (X). play(pos) places our stone; it returns -1 when we
// win or the board is full (draw), otherwise the grader's reply move.
// The program must never lose.
//
// Strategy: tactical search (negamax with alpha-beta pruning, move
// ordering by immediate wins/blocks, and a line-count evaluation) with
// per-variant depth and node budgets. 3x3 is solved exactly (full-depth
// minimax); 4x4 is searched to the end of the game subject to a node
// cap, falling back to the evaluation; the two cube variants use
// shallower searches on top of the same tactical rules (win, block,
// double threats are all visible to the evaluation through the large
// weight on nearly-complete lines).
#include <bits/stdc++.h>
using namespace std;

int play(int pos);

namespace {

struct Engine {
    int n = 3, D = 2, C = 9;                 // board: n^D cells
    vector<vector<int>> lines;               // all winning lines
    vector<vector<int>> linesOf;             // lines through each cell
    vector<int> board;                       // 0 empty, 1 us, 2 grader

    void init(int n_, int D_) {
        n = n_; D = D_; C = 1;
        for (int i = 0; i < D; i++) C *= n;
        board.assign(C, 0);
        lines.clear();
        linesOf.assign(C, {});
        auto coord = [&](int idx, int dim) {
            int p = 1;
            for (int i = 0; i < dim; i++) p *= n;
            return (idx / p) % n;
        };
        // directions with components in {-1,0,1}, first nonzero positive
        vector<array<int, 3>> dirs;
        for (int a = -1; a <= 1; a++) for (int b = -1; b <= 1; b++) for (int c = -1; c <= 1; c++) {
            if (D == 2 && c != 0) continue; // unused dimensions must stay 0
            array<int, 3> d = {a, b, c};
            bool zero = true, canon = false;
            for (int i = 0; i < 3; i++) if (d[i] != 0) { zero = false; canon = d[i] > 0; break; }
            if (!zero && canon) dirs.push_back(d);
        }
        set<vector<int>> seen;
        for (int s = 0; s < C; s++) {
            int sc[3];
            for (int i = 0; i < 3; i++) sc[i] = (i < D) ? coord(s, i) : 0;
            for (auto d : dirs) {
                vector<int> line;
                bool ok = true;
                for (int t = 0; t < n; t++) {
                    int cc[3];
                    for (int i = 0; i < 3; i++) {
                        cc[i] = sc[i] + t * d[i];
                        if (i < D && (cc[i] < 0 || cc[i] >= n)) ok = false;
                    }
                    if (!ok) break;
                    int idx = 0, p = 1;
                    for (int i = 0; i < D; i++) { idx += cc[i] * p; p *= n; }
                    line.push_back(idx);
                }
                if (ok && seen.insert(line).second) {
                    int id = (int)lines.size();
                    lines.push_back(line);
                    for (int cell : line) linesOf[cell].push_back(id);
                }
            }
        }
    }

    bool winsAt(int cell, int who) const {
        for (int lid : linesOf[cell]) {
            bool all = true;
            for (int c : lines[lid]) if (c != cell && board[c] != who) { all = false; break; }
            if (all) return true;
        }
        return false;
    }
    bool hasWon(int who) const {
        for (auto& ln : lines) {
            bool all = true;
            for (int c : ln) if (board[c] != who) { all = false; break; }
            if (all) return true;
        }
        return false;
    }
    int empties() const {
        int k = 0;
        for (int v : board) k += v == 0;
        return k;
    }
};

const int BIG = 1000000;
long long nodeBudget = 0, nodeCount = 0;
int W4[5] = {0, 1, 15, 400, 0};   // line weights, 4-in-a-row
int W3[4] = {0, 1, 24, 0};        // line weights, 3-in-a-row

int evaluate(const Engine& e, int me) {
    int opp = 3 - me;
    int score = 0;
    for (auto& ln : e.lines) {
        int a = 0, b = 0;
        for (int c : ln) {
            if (e.board[c] == me) a++;
            else if (e.board[c] == opp) b++;
        }
        if (a && b) continue;
        if (e.n == 4) score += (a ? W4[a] : 0) - (b ? W4[b] : 0);
        else score += (a ? W3[a] : 0) - (b ? W3[b] : 0);
    }
    return score;
}

// negamax from the perspective of `side` to move; lastMove is the move
// that produced this position (-1 at the root).
int search(Engine& e, int side, int depth, int alpha, int beta, int ply, int lastMove) {
    if (lastMove >= 0 && e.winsAt(lastMove, 3 - side)) return -(BIG - ply);
    if (depth == 0 || e.empties() == 0) return evaluate(e, side);
    if (++nodeCount > nodeBudget) return evaluate(e, side);
    // move ordering: immediate wins, blocks, then high-degree cells;
    // keys are precomputed once (the comparator must not mutate the board)
    vector<int> moves;
    vector<int> mkey;
    for (int i = 0; i < e.C; i++) if (e.board[i] == 0) {
        e.board[i] = side;
        bool w = e.winsAt(i, side);
        e.board[i] = 0;
        int k = w ? 0 : 2;
        if (!w) {
            e.board[i] = 3 - side;
            if (e.winsAt(i, 3 - side)) k = 1;
            e.board[i] = 0;
        }
        moves.push_back(i);
        mkey.push_back(k * 1000 - (int)e.linesOf[i].size());
    }
    vector<int> ord(moves.size());
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int x, int y) { return mkey[x] < mkey[y]; });
    int best = -BIG * 2;
    for (int oi : ord) {
        int m = moves[oi];
        e.board[m] = side;
        int v = -search(e, 3 - side, depth - 1, -beta, -alpha, ply + 1, m);
        e.board[m] = 0;
        if (v > best) best = v;
        if (best > alpha) alpha = best;
        if (alpha >= beta) break;
    }
    return best;
}

// Number of immediate threats (lines with n-1 stones of `who` and the
// last cell empty) that `who` would have after playing `cell`.
int threatsAfter(Engine& e, int cell, int who) {
    e.board[cell] = who;
    int t = 0;
    for (int lid : e.linesOf[cell]) {
        int a = 0, empty = 0;
        for (int c : e.lines[lid]) {
            if (e.board[c] == who) a++;
            else if (e.board[c] == 0) empty++;
        }
        if (a == e.n - 1 && empty == 1) t++;
    }
    e.board[cell] = 0;
    return t;
}

int chooseMove(Engine& e, int depth, long long budget) {
    // 1. take an immediate win
    for (int i = 0; i < e.C; i++) if (e.board[i] == 0) {
        e.board[i] = 1;
        bool w = e.winsAt(i, 1);
        e.board[i] = 0;
        if (w) return i;
    }
    // 2. block the grader's immediate win(s); two or more simultaneous
    //    threats cannot both be blocked, so block the first and hope
    int block = -1, nBlock = 0;
    for (int i = 0; i < e.C; i++) if (e.board[i] == 0) {
        e.board[i] = 2;
        bool w = e.winsAt(i, 2);
        e.board[i] = 0;
        if (w) { if (block < 0) block = i; nBlock++; }
    }
    if (nBlock == 1) return block;
    if (nBlock >= 2) return block;
    // 3. create a double threat (fork): the grader can block only one
    int forkMove = -1, forkBest = 1;
    for (int i = 0; i < e.C; i++) if (e.board[i] == 0) {
        int t = threatsAfter(e, i, 1);
        if (t > forkBest) { forkBest = t; forkMove = i; }
    }
    if (forkMove >= 0) return forkMove;
    // 4. defend against the grader's fork: occupy a single fork cell;
    //    against several, make an immediate threat of our own so the
    //    grader has to block instead of forking
    vector<int> oppForks;
    for (int i = 0; i < e.C; i++) if (e.board[i] == 0) {
        if (threatsAfter(e, i, 2) >= 2) oppForks.push_back(i);
    }
    if (oppForks.size() == 1) return oppForks[0];
    if (oppForks.size() >= 2) {
        // Counter-threat: make an immediate threat of our own, forcing the
        // grader to block it. The block is only a valid defence if the
        // forced blocking cell does not itself create a double threat.
        for (int i = 0; i < e.C; i++) if (e.board[i] == 0) {
            if (threatsAfter(e, i, 1) < 1) continue;
            // find the blocking cell b of our threat line through i
            e.board[i] = 1;
            int b = -1;
            for (int lid : e.linesOf[i]) {
                int a = 0, emp = 0, empCell = -1;
                for (int c : e.lines[lid]) {
                    if (e.board[c] == 1) a++;
                    else if (e.board[c] == 0) { emp++; empCell = c; }
                }
                if (a == e.n - 1 && emp == 1) { b = empCell; break; }
            }
            if (b < 0) { e.board[i] = 0; continue; }
            e.board[b] = 2; // grader is forced to block at b
            int oppWins = 0;
            for (int j = 0; j < e.C; j++) if (e.board[j] == 0) {
                e.board[j] = 2;
                if (e.winsAt(j, 2)) oppWins++;
                e.board[j] = 0;
            }
            e.board[b] = 0;
            e.board[i] = 0;
            if (oppWins <= 1) return i;
        }
        return oppForks[0];
    }
    // 5. search
    nodeBudget = budget;
    nodeCount = 0;
    int bestMove = -1, bestVal = -BIG * 2;
    int alpha = -BIG * 2;
    vector<int> moves;
    for (int i = 0; i < e.C; i++) if (e.board[i] == 0) moves.push_back(i);
    sort(moves.begin(), moves.end(), [&](int x, int y) {
        return e.linesOf[x].size() > e.linesOf[y].size();
    });
    for (int m : moves) {
        e.board[m] = 1;
        int v = -search(e, 2, depth - 1, -BIG * 2, -alpha, 1, m);
        e.board[m] = 0;
        if (v > bestVal) { bestVal = v; bestMove = m; }
        if (bestVal > alpha) alpha = bestVal;
    }
    return bestMove;
}

void playGame(int n, int D, int depth, long long budget) {
    Engine e;
    e.init(n, D);
    while (true) {
        if (e.empties() == 0) return;
        int d = min(depth, e.empties());
        int mv = chooseMove(e, d, budget);
        e.board[mv] = 1;
        int r = play(mv);
        if (r < 0) return; // -1: we won or the board is full; any other
                           // negative also ends the game defensively
        e.board[r] = 2;
    }
}

} // namespace

void ttt3x3() { playGame(3, 2, 9, (long long)4e9); }
void ttt4x4() { playGame(4, 2, 16, 250000); }
void ttt3x3x3() { playGame(3, 3, 6, 150000); }
void ttt4x4x4() { playGame(4, 3, 4, 80000); }

#ifndef LOCAL_TEST
int main() {
    string task;
    cin >> task;
    if (task == "3x3") ttt3x3();
    else if (task == "4x4") ttt4x4();
    else if (task == "3x3x3") ttt3x3x3();
    else if (task == "4x4x4") ttt4x4x4();
    return 0;
}
#endif
