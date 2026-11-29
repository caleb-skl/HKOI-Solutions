#include <bits/stdc++.h>
using namespace std;

// M2412 Piston. Sparse simulation. A piston is an object with a base
// cell; a permanent piston ('v', faces south), once activated, also
// occupies the cell south of its base with its head forever after.
// A temporary piston ('>', faces east) extends its head only during
// its activation second, then retracts it, so at any action boundary
// it occupies one cell. Glue: a permanent base is glued on its north
// side, a permanent head on its south side, a temporary base on its
// north and south sides, a temporary head never. Two pistons are
// connected when a glued side of one touches a glued side of the
// other. Activating a piston pushes the piston in front of its head
// (if any) one cell in the facing direction, together with its whole
// glue-connected group, and transitively whatever that group runs
// into; the activating piston itself never moves. (These rules were
// verified against the sample: its later activations address pistons
// at exactly the locations this simulation moves them to, and all
// three query answers match.) The activating piston's own group is
// treated as anchored; if a push chain would run into the activator
// itself, the activation is skipped (the statement does not cover
// that configuration).

struct Piston {
    char type; // 'v' or '>'
    int x, y;  // base position
    bool extended = false; // permanent only: head at (x+1, y)
};

static inline long long key64(int x, int y) { return (static_cast<long long>(x) << 32) | (unsigned int)y; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<Piston> ps;
    unordered_map<long long, int> occ; // cell -> piston id (base or head cell)
    auto cells_of = [&](const Piston &p) {
        vector<pair<int, int>> cs = {{p.x, p.y}};
        if (p.type == 'v' && p.extended) cs.push_back({p.x + 1, p.y});
        return cs;
    };
    auto add_occ = [&](int id) { for (auto &c : cells_of(ps[id])) occ[key64(c.first, c.second)] = id; };
    auto remove_occ = [&](int id) { for (auto &c : cells_of(ps[id])) occ.erase(key64(c.first, c.second)); };
    for (int i = 1; i <= N; i++) {
        string row; cin >> row;
        for (int j = 0; j < (int)row.size(); j++) {
            if (row[j] == 'v' || row[j] == '>') {
                int id = (int)ps.size();
                ps.push_back({row[j], i, j + 1, false});
                occ[key64(i, j + 1)] = id;
            }
        }
    }
    const int DX[4] = {-1, 1, 0, 0}; // N, S, E, W as (dx, dy): N=(-1,0), S=(1,0), E=(0,1), W=(0,-1)
    const int DY[4] = {0, 0, 1, -1};
    auto side_glued = [&](const Piston &p, int cellx, int celly, int dir) -> bool {
        bool isBase = (cellx == p.x && celly == p.y);
        if (isBase) {
            if (p.type == 'v') return dir == 0; // north
            return dir == 0 || dir == 1;        // north or south
        }
        // head cell (permanent, extended): south side glued
        return dir == 1;
    };
    function<vector<int>(int)> component = [&](int start) {
        vector<int> comp;
        unordered_set<int> seen;
        queue<int> q;
        seen.insert(start); q.push(start);
        while (!q.empty()) {
            int id = q.front(); q.pop();
            comp.push_back(id);
            for (auto &c : cells_of(ps[id])) {
                for (int d = 0; d < 4; d++) {
                    auto it = occ.find(key64(c.first + DX[d], c.second + DY[d]));
                    if (it == occ.end()) continue;
                    int nid = it->second;
                    if (nid == id || seen.count(nid)) continue;
                    // glued both ways?
                    int od = d ^ 1;
                    if (side_glued(ps[id], c.first, c.second, d) &&
                        side_glued(ps[nid], c.first + DX[d], c.second + DY[d], od)) {
                        seen.insert(nid); q.push(nid);
                    }
                }
            }
        }
        return comp;
    };
    int T; cin >> T;
    string out;
    for (int qq = 0; qq < T; qq++) {
        int a; cin >> a;
        if (a == 2) {
            int U, V; cin >> U >> V;
            out += occ.count(key64(U, V)) ? "No\n" : "Yes\n";
            continue;
        }
        int X, Y; char P;
        cin >> X >> Y >> P;
        auto itA = occ.find(key64(X, Y));
        if (itA == occ.end()) continue; // should not happen per statement
        int A = itA->second;
        Piston &pa = ps[A];
        int dir = (pa.type == 'v') ? 1 : 2; // south or east index into DX/DY
        if (pa.type == 'v' && pa.extended) continue; // can be activated once only
        int tx = pa.x + DX[dir], ty = pa.y + DY[dir];
        auto itB = occ.find(key64(tx, ty));
        bool blocked_by_A = false;
        if (itB != occ.end()) {
            // compute pushed set: component of B plus blocking closure
            unordered_set<int> pushed;
            queue<int> work;
            for (int id : component(itB->second)) if (id != A && !pushed.count(id)) { pushed.insert(id); work.push(id); }
            while (!work.empty()) {
                int id = work.front(); work.pop();
                for (auto &c : cells_of(ps[id])) {
                    auto it2 = occ.find(key64(c.first + DX[dir], c.second + DY[dir]));
                    if (it2 == occ.end()) continue;
                    int nid = it2->second;
                    if (nid == A) { blocked_by_A = true; continue; }
                    if (!pushed.count(nid)) {
                        for (int cid : component(nid)) if (cid != A && !pushed.count(cid)) { pushed.insert(cid); work.push(cid); }
                    }
                }
            }
            if (!blocked_by_A) {
                for (int id : pushed) remove_occ(id);
                for (int id : pushed) { ps[id].x += DX[dir]; ps[id].y += DY[dir]; }
                for (int id : pushed) add_occ(id);
            }
        }
        if (!blocked_by_A) {
            if (pa.type == 'v') {
                pa.extended = true;
                occ[key64(pa.x + 1, pa.y)] = A;
            }
            // temporary: head retracts within the same second; nothing persists
        }
    }
    cout << out;
    return 0;
}
