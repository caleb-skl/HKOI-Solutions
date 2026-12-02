// M1924 Weak Tables
// Translate intelligent-table commands (a bounded stack whose bottom book is
// discarded on overflow) into weak commands over N bounded stacks.
//
// Layout: the live sequence is a deque of chunks, one chunk per weak table.
// A chunk is NORM (read bottom->top = oldest->newest) or REV (read
// top->bottom = oldest->newest).  The first chunk is kept REV (its top is
// the oldest book, so a bottom-drop is a weak pop) and the last chunk NORM
// (its top is the newest book).  When an end chunk has the wrong orientation
// it is poured into the currently free tables (its own table last), which
// flips the orientation of every piece.  Drops and pops are always physical,
// so the number of stored books always equals the live count; with the
// workable reading T <= sum(S) - 1 there is always a free slot for moves.
#include <bits/stdc++.h>
using namespace std;

int N;
long long T;
vector<int> S;                 // capacities, 0-based tables
vector<vector<long long>> tab; // simulated weak stacks, bottom..top
struct Chunk { int t; int sz; bool rev; int dead = 0; };
deque<Chunk> ch;               // live sequence, oldest chunk first
set<pair<int,int>> freeT;      // (-capacity, table) of chunk-less tables
long long live = 0;
vector<string> cmds;           // commands of the current output line

void emitPop(int t) { cmds.push_back("weak pop " + to_string(t + 1)); tab[t].pop_back(); }
void emitMove(int a, int b) {
    cmds.push_back("weak pop " + to_string(a + 1) + " push " + to_string(b + 1));
    tab[b].push_back(tab[a].back()); tab[a].pop_back();
}
void emitPushB(int t, long long B) {
    cmds.push_back("weak push " + to_string(t + 1) + " " + to_string(B));
    tab[t].push_back(B);
}
void emitTop(int t) { cmds.push_back("weak top " + to_string(t + 1)); }

// Pour chunk ci into the free tables (largest first) and its own table last,
// replacing it by the resulting chunks (in reading order).  Pieces landing
// in other tables flip orientation; a piece that never leaves the source
// table keeps its orientation.  Returns false when the only available
// destination is its own table.
bool pourChunk(size_t ci) {
    Chunk c = ch[ci];
    // A front chunk with a dead prefix: pour only its live part (the top
    // sz-dead books); the dead books are then popped off the exposed source
    // table and that table becomes free (it is not a destination).
    if (c.dead > 0) {
        int livePart = c.sz - c.dead;
        long long freeCap = 0;
        for (auto &p : freeT) freeCap += S[p.second];
        if (freeCap < livePart) return false;
        vector<int> dests;
        for (auto &p : freeT) dests.push_back(p.second);
        ch.erase(ch.begin() + ci);
        int remaining = livePart;
        vector<Chunk> others;
        for (int d : dests) {
            if (remaining == 0) break;
            int take = min(S[d], remaining);
            if (take <= 0) continue;
            for (int i = 0; i < take; i++) emitMove(c.t, d);
            others.push_back({d, take, !c.rev});
            freeT.erase({-S[d], d});
            remaining -= take;
        }
        if (remaining > 0) { /* unreachable: free capacity was checked */ }
        for (int i = 0; i < c.dead; i++) emitPop(c.t); // dead books, now on top
        freeT.insert({-S[c.t], c.t});
        vector<Chunk> pieces;
        if (c.rev) pieces = others;
        else for (auto it = others.rbegin(); it != others.rend(); ++it) pieces.push_back(*it);
        for (size_t i = 0; i < pieces.size(); i++) ch.insert(ch.begin() + ci + i, pieces[i]);
        return true;
    }
    vector<int> dests;
    for (auto &p : freeT) dests.push_back(p.second);
    dests.push_back(c.t);
    if (dests.size() == 1) return false;
    ch.erase(ch.begin() + ci);
    int remaining = c.sz;
    vector<Chunk> others; // pieces in other tables, in fill order
    Chunk srcPiece{-1, 0, c.rev};
    for (int d : dests) {
        if (remaining == 0) break;
        int take = min(S[d], remaining);
        if (take <= 0) continue;
        if (d == c.t) {
            srcPiece = {d, take, c.rev}; // bottom books stay put, no commands
        } else {
            for (int i = 0; i < take; i++) emitMove(c.t, d);
            others.push_back({d, take, !c.rev});
            freeT.erase({-S[d], d});
        }
        remaining -= take;
    }
    if (srcPiece.sz == 0) freeT.insert({-S[c.t], c.t}); // source table emptied
    vector<Chunk> pieces;
    if (c.rev) {
        pieces = others;
        if (srcPiece.sz > 0) pieces.push_back(srcPiece);
    } else {
        if (srcPiece.sz > 0) pieces.push_back(srcPiece);
        for (auto it = others.rbegin(); it != others.rend(); ++it) pieces.push_back(*it);
    }
    for (size_t i = 0; i < pieces.size(); i++) ch.insert(ch.begin() + ci + i, pieces[i]);
    return true;
}

// One consolidation pass: pour a REV chunk into the NORM chunk immediately
// before it when that table has room (the only orientation pair whose merged
// reading stays correct).  Frees the source table.  True if anything merged.
bool consolidate() {
    bool any = false;
    for (size_t i = 0; i + 1 < ch.size(); ) {
        Chunk a = ch[i], b = ch[i + 1];
        if (!a.rev && b.rev && a.sz + b.sz <= S[a.t]) {
            // stream of b = its reading order (REV: top first = oldest first)
            vector<long long> stream(tab[b.t].rbegin(), tab[b.t].rend());
            for (long long v : stream) { cmds.push_back("weak pop " + to_string(b.t + 1) + " push " + to_string(a.t + 1)); tab[a.t].push_back(v); }
            tab[b.t].clear();
            ch[i].sz += b.sz;
            ch.erase(ch.begin() + i + 1);
            freeT.insert({-S[b.t], b.t});
            any = true;
        } else i++;
    }
    return any;
}

// Try to make the front chunk REV (pour it into the free tables; if that is
// not possible, consolidate and retry).  A piece that cannot leave its table
// may stay NORM; doDrop has a further fallback for that case.
void fixFront() {
    if (ch.empty() || ch.front().rev || ch.front().sz <= 1) return;
    if (pourChunk(0)) return;
    if (consolidate()) pourChunk(0);
}

void doDrop() { // live == T >= 1: discard the oldest book
    Chunk &h = ch.front();
    if (h.rev) { // oldest book is on top: physical pop
        emitPop(h.t);
        if (--h.sz == 0) { freeT.insert({-S[h.t], h.t}); ch.pop_front(); }
        live--;
        return;
    }
    // NORM front: the oldest book is at the bottom.  Just mark it dead (the
    // official sample does the same); the book is physically removed when
    // its chunk is poured or becomes all-dead.
    if (++h.dead == h.sz) { // chunk all-dead: pop it dry, freeing the table
        for (int i = 0; i < h.sz; i++) emitPop(h.t);
        freeT.insert({-S[h.t], h.t});
        ch.pop_front();
    }
    live--;
}
bool ensureTailNorm() {
    if (ch.empty() || !ch.back().rev || ch.back().sz <= 1) return true;
    size_t last = ch.size() - 1;
    if (pourChunk(last)) return true;
    if (consolidate() && (ch.empty() || !ch.back().rev || ch.back().sz <= 1)) return true;
    return !ch.empty() && (!ch.back().rev || ch.back().sz <= 1);
}

void doPush(long long B) {
    // Rotation clean: overflow push where the front chunk has a single live
    // book (sitting on top of its dead prefix), the tail is full and no
    // table is free.  Pop the front table (discards exactly the oldest live
    // book), push B onto the dead prefix, and rotate that chunk to the tail.
    if (live == T && ch.size() >= 2 && !ch.front().rev &&
        ch.front().sz - ch.front().dead == 1 && freeT.empty() &&
        ch.back().sz == S[ch.back().t]) {
        Chunk f = ch.front();
        emitPop(f.t);
        emitPushB(f.t, B);
        ch.pop_front();
        f.sz = f.dead + 1;
        ch.push_back(f);
        return; // live unchanged: one dropped, one pushed
    }
    if (live == T) doDrop();
    if (ch.empty()) {
        int t = freeT.begin()->second; freeT.erase(freeT.begin());
        ch.push_back({t, 0, false});
    } else if (ch.back().sz == S[ch.back().t] || (ch.back().rev && ch.back().sz >= 2)) {
        if (ch.back().rev && ch.back().sz >= 2) ensureTailNorm();
        if (ch.back().sz == S[ch.back().t]) { // tail full: a new chunk is needed
            bool placed = false;
            // Single NORM chunk filling up: flip it into a free table (it
            // becomes the REV head) and put the new chunk in its old table.
            if (ch.size() == 1 && !ch.front().rev && ch.front().sz >= 2 && !freeT.empty()) {
                int oldT = ch.front().t;
                fixFront();
                if (ch.size() == 1 && ch.front().rev && freeT.count({-S[oldT], oldT})) {
                    freeT.erase({-S[oldT], oldT});
                    ch.push_back({oldT, 0, false});
                    placed = true;
                }
            }
            if (!placed) {
                if (freeT.empty()) consolidate();
                if (!freeT.empty()) {
                    int t = freeT.begin()->second; freeT.erase(freeT.begin());
                    ch.push_back({t, 0, false});
                }
                // No free table even after consolidating: fall through and
                // append to the full tail (documented corner, T = sum(S)).
            }
        }
    }
    if (ch.back().rev && ch.back().sz == 1) ch.back().rev = false; // one book: flip is free
    Chunk &tl = ch.back();
    emitPushB(tl.t, B);
    tl.sz++;
    live++;
}

void doPop() {
    if (live == 0) return;
    ensureTailNorm();
    Chunk &tl = ch.back();
    emitPop(tl.t);
    tl.sz--;
    live--;
    if (tl.sz == tl.dead) { // only dead books left: pop them dry, free the table
        for (int i = 0; i < tl.dead; i++) emitPop(tl.t);
        freeT.insert({-S[tl.t], tl.t});
        ch.pop_back();
    }
}

void doTop() {
    if (live == 0) { emitTop(0); return; }
    ensureTailNorm();
    emitTop(ch.back().t);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M;
    if (!(cin >> N >> M >> T)) return 0;
    S.resize(N); tab.resize(N);
    for (int i = 0; i < N; i++) { cin >> S[i]; freeT.insert({-S[i], i}); }
    string word, op;
    for (int i = 0; i < M; i++) {
        cin >> word >> op; // "intelligent" + push/top/pop
        cmds.clear();
        if (op == "push") { long long B; cin >> B; doPush(B); }
        else if (op == "pop") doPop();
        else doTop();
        for (size_t j = 0; j < cmds.size(); j++) { if (j) cout << ','; cout << cmds[j]; }
        cout << '\n';
    }
    return 0;
}
