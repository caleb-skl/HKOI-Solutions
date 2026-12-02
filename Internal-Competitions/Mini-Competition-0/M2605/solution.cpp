// M2605 Valentine Messengers
// Messenger i must make U/D/L/R instructed steps; an
// instruction for direction k may be misread as the
// direction T_i[k].  Writing m_k for the number of misreads
// of instruction k, the final position is
//   base + sum_k m_k * delta_k,   0 <= m_k <= count_k,
// where base is the no-misread destination and
// delta_k = e(T_i[k]) - e(k).  So the reachable set is a
// lattice zonotope.  Its intersection with the plane is cut
// out by the strips in the four linear forms x, y, x+y, x-y
// (min/max of each form over the zonotope), plus a parity
// condition: if any delta_k is diagonal, exactly the points
// with x + y == base_x + base_y (mod 2) occur; otherwise
// x == base_x and y == base_y (mod 2).  (Both facts verified
// exhaustively against brute force for all 24 remappings.)
// The deltas use at most 3 of the 4 direction lines (an
// x-flip and a y-flip together exclude one diagonal), so 3
// strips suffice; counting lovers inside then is a 3D
// orthogonal range count per (strip-triple, parity-class)
// group, done offline with CDQ divide and conquer.
#include <bits/stdc++.h>
using namespace std;

// ---------- CDQ 3D dominance counting ----------
// Count points (a,b,c) with a<=X, b<=Y, c<=Z for many queries.
struct Ev {
    int a, b, c;
    int type; // 0 point, 1 query
    int sign;
    int id;
};
struct CDQ {
    vector<Ev> e, tmp;
    vector<int> bit;
    vector<long long> ans;
    void bitAdd(int i, int v) { for (; i < (int)bit.size(); i += i & -i) bit[i] += v; }
    int bitSum(int i) const { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
    void cdq(int l, int r) {
        if (l >= r) return;
        int mid = (l + r) / 2;
        cdq(l, mid);
        cdq(mid + 1, r);
        // Both halves are now sorted by b (and still hold the same
        // element sets as the a-order split).  Merge step: points
        // from the left half contribute to queries in the right.
        int i = l, j = mid + 1, k = l;
        while (i <= mid && j <= r) {
            if (e[i].b <= e[j].b) {
                if (e[i].type == 0) bitAdd(e[i].c, 1);
                tmp[k++] = e[i++];
            } else {
                if (e[j].type == 1) ans[e[j].id] += (long long)e[j].sign * bitSum(e[j].c);
                tmp[k++] = e[j++];
            }
        }
        while (i <= mid) {
            if (e[i].type == 0) bitAdd(e[i].c, 1);
            tmp[k++] = e[i++];
        }
        while (j <= r) {
            if (e[j].type == 1) ans[e[j].id] += (long long)e[j].sign * bitSum(e[j].c);
            tmp[k++] = e[j++];
        }
        for (int t = l; t <= mid; t++) if (e[t].type == 0) bitAdd(e[t].c, -1);
        for (int t = l; t <= r; t++) e[t] = tmp[t];
    }
    // points: (a,b,c); queries: box [lo,hi] per dim -> counts
    vector<long long> run(const vector<array<int, 3>>& pts,
                          const vector<array<int, 6>>& boxes) {
        vector<int> allc;
        allc.reserve(pts.size() + boxes.size() * 8);
        for (auto& p : pts) allc.push_back(p[2]);
        int Q = boxes.size();
        struct QEv { int X, Y, Z, sign, id; };
        vector<QEv> qs;
        for (int i = 0; i < Q; i++) {
            auto& b = boxes[i];
            for (int mask = 0; mask < 8; mask++) {
                int X = (mask & 1) ? b[0] - 1 : b[3];
                int Y = (mask & 2) ? b[1] - 1 : b[4];
                int Z = (mask & 4) ? b[2] - 1 : b[5];
                int bits = __builtin_popcount(mask);
                qs.push_back({X, Y, Z, (bits % 2 == 0) ? 1 : -1, i});
                allc.push_back(Z);
            }
        }
        sort(allc.begin(), allc.end());
        allc.erase(unique(allc.begin(), allc.end()), allc.end());
        auto cidx = [&](int v) { return (int)(lower_bound(allc.begin(), allc.end(), v) - allc.begin()) + 1; };
        e.clear();
        for (auto& p : pts) e.push_back({p[0], p[1], cidx(p[2]), 0, 0, -1});
        for (auto& q : qs) e.push_back({q.X, q.Y, cidx(q.Z), 1, q.sign, q.id});
        sort(e.begin(), e.end(), [](const Ev& u, const Ev& v) {
            if (u.a != v.a) return u.a < v.a;
            return u.type < v.type;
        });
        tmp.resize(e.size());
        bit.assign(allc.size() + 2, 0);
        ans.assign(Q, 0);
        if (!e.empty()) cdq(0, (int)e.size() - 1);
        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    struct Msg { string T; int c[4]; };
    vector<Msg> msgs(N);
    const string S = "UDLR";
    const int EX[4] = {0, 0, -1, 1};  // U D L R
    const int EY[4] = {1, -1, 0, 0};
    for (int i = 0; i < N; i++) {
        cin >> msgs[i].T >> msgs[i].c[0] >> msgs[i].c[1] >> msgs[i].c[2] >> msgs[i].c[3];
    }
    int M;
    cin >> M;
    vector<array<int, 2>> lovers(M);
    for (int i = 0; i < M; i++) cin >> lovers[i][0] >> lovers[i][1];
    auto phi = [](int idx, int x, int y) {
        switch (idx) {
            case 0: return x;
            case 1: return y;
            case 2: return x + y;
            default: return x - y;
        }
    };
    struct Query { int triple[3]; int lo[3]; int hi[3]; int cls; int id; };
    vector<Query> queries;
    vector<long long> answer(N, 0);
    for (int i = 0; i < N; i++) {
        auto& ms = msgs[i];
        int bx = ms.c[3] - ms.c[2]; // R - L
        int by = ms.c[0] - ms.c[1]; // U - D
        // deltas per instruction
        int dx[4], dy[4];
        bool hasDiag = false;
        bool facetPhi[4] = {false, false, false, false};
        for (int k = 0; k < 4; k++) {
            int pk = (int)S.find(ms.T[k]);
            dx[k] = EX[pk] - EX[k];
            dy[k] = EY[pk] - EY[k];
            if (ms.c[k] > 0 && (dx[k] || dy[k])) {
                if (dx[k] && dy[k]) hasDiag = true;
                // line of delta -> facet phi index
                if (dy[k] == 0) facetPhi[1] = true;       // horizontal delta: strip on y
                else if (dx[k] == 0) facetPhi[0] = true;  // vertical delta: strip on x
                else if (dx[k] * dy[k] > 0) facetPhi[3] = true; // (1,1) line: strip on v=x-y
                else facetPhi[2] = true;                        // (1,-1) line: strip on u=x+y
            }
        }
        // bounds of each phi over the zonotope
        int lo4[4], hi4[4];
        for (int f = 0; f < 4; f++) {
            int base = phi(f, bx, by);
            int lo = base, hi = base;
            for (int k = 0; k < 4; k++) {
                int v = phi(f, dx[k], dy[k]);
                if (v > 0) hi += ms.c[k] * v; else lo += ms.c[k] * v;
            }
            lo4[f] = lo; hi4[f] = hi;
        }
        // choose triple: all facet phis, padded in order 0,1,2,3
        int triple[3], tc = 0;
        for (int f = 0; f < 4 && tc < 3; f++) if (facetPhi[f]) triple[tc++] = f;
        for (int f = 0; f < 4 && tc < 3; f++) if (!facetPhi[f]) triple[tc++] = f;
        sort(triple, triple + 3);
        // allowed parity classes (px, py) encoded px*2+py
        int classes[2], ncls = 0;
        int bpx = ((bx % 2) + 2) % 2, bpy = ((by % 2) + 2) % 2;
        if (hasDiag) {
            for (int px = 0; px < 2; px++) for (int py = 0; py < 2; py++)
                if ( (px + py) % 2 == (bpx + bpy) % 2 ) classes[ncls++] = px * 2 + py;
        } else {
            classes[ncls++] = bpx * 2 + bpy;
        }
        for (int ci = 0; ci < ncls; ci++) {
            Query q;
            q.id = i; q.cls = classes[ci];
            for (int d = 0; d < 3; d++) {
                q.triple[d] = triple[d];
                q.lo[d] = lo4[triple[d]];
                q.hi[d] = hi4[triple[d]];
            }
            queries.push_back(q);
        }
    }
    // group queries by (triple, class)
    sort(queries.begin(), queries.end(), [](const Query& a, const Query& b) {
        for (int d = 0; d < 3; d++) if (a.triple[d] != b.triple[d]) return a.triple[d] < b.triple[d];
        return a.cls < b.cls;
    });
    // lovers by class
    vector<array<int, 2>> loversByClass[4];
    for (auto& p : lovers) {
        int px = ((p[0] % 2) + 2) % 2, py = ((p[1] % 2) + 2) % 2;
        loversByClass[px * 2 + py].push_back(p);
    }
    CDQ solver;
    size_t s = 0;
    while (s < queries.size()) {
        size_t t = s;
        while (t < queries.size() &&
               queries[t].cls == queries[s].cls &&
               queries[t].triple[0] == queries[s].triple[0] &&
               queries[t].triple[1] == queries[s].triple[1] &&
               queries[t].triple[2] == queries[s].triple[2]) t++;
        vector<array<int, 3>> pts;
        for (auto& p : loversByClass[queries[s].cls]) {
            pts.push_back({phi(queries[s].triple[0], p[0], p[1]),
                           phi(queries[s].triple[1], p[0], p[1]),
                           phi(queries[s].triple[2], p[0], p[1])});
        }
        vector<array<int, 6>> boxes;
        for (size_t u = s; u < t; u++) {
            auto& q = queries[u];
            boxes.push_back({q.lo[0], q.lo[1], q.lo[2], q.hi[0], q.hi[1], q.hi[2]});
        }
        auto res = solver.run(pts, boxes);
        for (size_t u = s; u < t; u++) answer[queries[u].id] += res[u - s];
        s = t;
    }
    for (int i = 0; i < N; i++) cout << answer[i] << "\n";
    return 0;
}
