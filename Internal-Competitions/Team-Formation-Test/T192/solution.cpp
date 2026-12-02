#include <bits/stdc++.h>
using namespace std;
// Per node, for each colour c: statistics of blocks of cells != c (pref/suff/total
// block contributions) and of blocks of cells == c. Colour rotation permutes the
// per-colour data; assignment rebuilds from (len, colour).
struct Node {
    long long totNe[3], totEq[3];
    int prefNe[3], suffNe[3], prefEq[3], suffEq[3];
    int len = 0;
};
const int MAXN = 400000;
int N, Q;
vector<Node> seg;
vector<int> lazySet; // -1 none, else colour
vector<int> lazyRot; // 0..2

Node mergeNode(const Node &L, const Node &R) {
    if (L.len == 0) return R;
    if (R.len == 0) return L;
    Node res;
    res.len = L.len + R.len;
    for (int c = 0; c < 3; c++) {
        res.totNe[c] = L.totNe[c] + R.totNe[c];
        if (L.suffNe[c] > 0 && R.prefNe[c] > 0) {
            long long a = L.suffNe[c], b = R.prefNe[c];
            res.totNe[c] += (a + b) * (a + b + 1) / 2 - a * (a + 1) / 2 - b * (b + 1) / 2;
        }
        res.prefNe[c] = (L.prefNe[c] == L.len) ? L.len + R.prefNe[c] : L.prefNe[c];
        res.suffNe[c] = (R.suffNe[c] == R.len) ? R.len + L.suffNe[c] : R.suffNe[c];
        res.totEq[c] = L.totEq[c] + R.totEq[c];
        if (L.suffEq[c] > 0 && R.prefEq[c] > 0) {
            long long a = L.suffEq[c], b = R.prefEq[c];
            res.totEq[c] += (a + b) * (a + b + 1) / 2 - a * (a + 1) / 2 - b * (b + 1) / 2;
        }
        res.prefEq[c] = (L.prefEq[c] == L.len) ? L.len + R.prefEq[c] : L.prefEq[c];
        res.suffEq[c] = (R.suffEq[c] == R.len) ? R.len + L.suffEq[c] : R.suffEq[c];
    }
    return res;
}
Node makeLeaf(int colour) {
    Node nd; nd.len = 1;
    for (int c = 0; c < 3; c++) {
        bool eq = (colour == c);
        nd.totNe[c] = eq ? 0 : 1; nd.prefNe[c] = nd.suffNe[c] = eq ? 0 : 1;
        nd.totEq[c] = eq ? 1 : 0; nd.prefEq[c] = nd.suffEq[c] = eq ? 1 : 0;
    }
    return nd;
}
Node makeUniform(int len, int colour) {
    Node nd; nd.len = len;
    for (int c = 0; c < 3; c++) {
        bool eq = (colour == c);
        nd.totNe[c] = eq ? 0 : (long long)len * (len + 1) / 2;
        nd.prefNe[c] = nd.suffNe[c] = eq ? 0 : len;
        nd.totEq[c] = eq ? (long long)len * (len + 1) / 2 : 0;
        nd.prefEq[c] = nd.suffEq[c] = eq ? len : 0;
    }
    return nd;
}
void applyRot(int idx, int r) {
    r %= 3; if (r == 0) return;
    Node &nd = seg[idx];
    Node old = nd;
    for (int c = 0; c < 3; c++) {
        int src = (c - r + 3) % 3; // cell of colour src becomes colour c... careful:
        // rotating colours: colour x -> x + r. New stats for colour c describe cells
        // whose NEW colour is c, i.e. old colour (c - r) mod 3.
        nd.totNe[c] = old.totNe[src]; nd.prefNe[c] = old.prefNe[src]; nd.suffNe[c] = old.suffNe[src];
        nd.totEq[c] = old.totEq[src]; nd.prefEq[c] = old.prefEq[src]; nd.suffEq[c] = old.suffEq[src];
    }
    if (lazySet[idx] != -1) lazySet[idx] = (lazySet[idx] + r) % 3;
    else lazyRot[idx] = (lazyRot[idx] + r) % 3;
}
void applySet(int idx, int colour) {
    seg[idx] = makeUniform(seg[idx].len, colour);
    lazySet[idx] = colour;
    lazyRot[idx] = 0;
}
void push(int idx) {
    if (lazySet[idx] != -1) {
        applySet(idx * 2, lazySet[idx]);
        applySet(idx * 2 + 1, lazySet[idx]);
        lazySet[idx] = -1;
    }
    if (lazyRot[idx] != 0) {
        applyRot(idx * 2, lazyRot[idx]);
        applyRot(idx * 2 + 1, lazyRot[idx]);
        lazyRot[idx] = 0;
    }
}
void build(int idx, int l, int r, const string &s) {
    lazySet[idx] = -1; lazyRot[idx] = 0;
    if (l == r) { seg[idx] = makeLeaf(s[l - 1] == 'R' ? 0 : s[l - 1] == 'G' ? 1 : 2); return; }
    int m = (l + r) / 2;
    build(idx * 2, l, m, s); build(idx * 2 + 1, m + 1, r, s);
    seg[idx] = mergeNode(seg[idx * 2], seg[idx * 2 + 1]);
}
void updateSet(int idx, int l, int r, int ql, int qr, int colour) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) { applySet(idx, colour); return; }
    push(idx);
    int m = (l + r) / 2;
    updateSet(idx * 2, l, m, ql, qr, colour);
    updateSet(idx * 2 + 1, m + 1, r, ql, qr, colour);
    seg[idx] = mergeNode(seg[idx * 2], seg[idx * 2 + 1]);
}
void updateRot(int idx, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) { applyRot(idx, 1); return; }
    push(idx);
    int m = (l + r) / 2;
    updateRot(idx * 2, l, m, ql, qr);
    updateRot(idx * 2 + 1, m + 1, r, ql, qr);
    seg[idx] = mergeNode(seg[idx * 2], seg[idx * 2 + 1]);
}
Node query(int idx, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return seg[idx];
    push(idx);
    int m = (l + r) / 2;
    if (qr <= m) return query(idx * 2, l, m, ql, qr);
    if (ql > m) return query(idx * 2 + 1, m + 1, r, ql, qr);
    return mergeNode(query(idx * 2, l, m, ql, qr), query(idx * 2 + 1, m + 1, r, ql, qr));
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> N)) return 0;
    cin >> s;
    seg.assign(4 * N + 4, Node());
    lazySet.assign(4 * N + 4, -1);
    lazyRot.assign(4 * N + 4, 0);
    build(1, 1, N, s);
    cin >> Q;
    for (int i = 0; i < Q; i++) {
        int t, x, y;
        cin >> t >> x >> y;
        if (t == 1) {
            char C; cin >> C;
            int colour = (C == 'R' ? 0 : C == 'G' ? 1 : 2);
            updateSet(1, 1, N, x, y, colour);
        } else if (t == 2) {
            updateRot(1, 1, N, x, y);
        } else {
            Node nd = query(1, 1, N, x, y);
            long long len = y - x + 1;
            long long total = len * (len + 1) / 2;
            long long ans = total;
            for (int c = 0; c < 3; c++) ans -= nd.totNe[c];
            for (int c = 0; c < 3; c++) ans += nd.totEq[c];
            cout << ans << "\n";
        }
    }
    return 0;
}
