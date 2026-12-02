#include <bits/stdc++.h>
using namespace std;

// PC2415: work on the difference array D_i = A_{i+1} - A_i.
// A range add on A[L..R] changes only D_{L-1} (+x) and
// D_R (-x): point updates. A segment tree over D stores,
// per node, hasPos / hasNeg / hasZero and whether the sign
// pattern is of the form +* -* (no negative before a
// positive). Queries on A[L..R] read D[L..R-1]:
//   all equal        <=> no pos and no neg
//   strictly inc     <=> all pos (no neg, no zero)
//   strictly dec     <=> all neg
//   bitonic          <=> pattern ok, both signs present,
//                        no zero
// An empty D range (L == R) makes types 2-4 true, as the
// statement specifies.

struct Node {
    bool hasPos = false, hasNeg = false, hasZero = false, good = true;
};

Node mergeNode(const Node& L, const Node& R) {
    Node res;
    res.hasPos = L.hasPos || R.hasPos;
    res.hasNeg = L.hasNeg || R.hasNeg;
    res.hasZero = L.hasZero || R.hasZero;
    res.good = L.good && R.good && !(L.hasNeg && R.hasPos);
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> A(N + 2, 0);
    for (int i = 1; i <= N; i++) cin >> A[i];
    int SZ = 1;
    while (SZ < N) SZ *= 2;
    vector<Node> seg(2 * SZ);
    for (int i = 1; i < N; i++) {
        long long d = A[i + 1] - A[i];
        Node& nd = seg[SZ + i - 1];
        nd.hasPos = d > 0;
        nd.hasNeg = d < 0;
        nd.hasZero = d == 0;
        nd.good = true;
    }
    for (int i = SZ - 1; i >= 1; i--) seg[i] = mergeNode(seg[2 * i], seg[2 * i + 1]);
    auto pointUpdate = [&](int pos, long long deltaSign, long long newVal) {
        (void)deltaSign;
        int p = SZ + pos - 1;
        seg[p].hasPos = newVal > 0;
        seg[p].hasNeg = newVal < 0;
        seg[p].hasZero = newVal == 0;
        seg[p].good = true;
        for (p >>= 1; p >= 1; p >>= 1) {
            seg[p] = mergeNode(seg[2 * p], seg[2 * p + 1]);
            if (p == 1) break;
        }
    };
    auto rangeQuery = [&](int l, int r) {  // inclusive, 1-based over D positions 1..N-1
        Node left, right;
        bool hasL = false, hasR = false;
        int a = SZ + l - 1, b = SZ + r - 1;
        while (a <= b) {
            if (a % 2 == 1) { left = hasL ? mergeNode(left, seg[a]) : seg[a]; hasL = true; a++; }
            if (b % 2 == 0) { right = hasR ? mergeNode(seg[b], right) : seg[b]; hasR = true; b--; }
            a >>= 1; b >>= 1;
        }
        if (hasL && hasR) return mergeNode(left, right);
        return hasL ? left : right;
    };
    vector<long long> D(N + 2, 0);
    for (int i = 1; i < N; i++) D[i] = A[i + 1] - A[i];
    int Q;
    cin >> Q;
    while (Q--) {
        int type, L, R;
        cin >> type >> L >> R;
        if (type == 1) {
            long long x;
            cin >> x;
            if (L > 1) { D[L - 1] += x; pointUpdate(L - 1, 0, D[L - 1]); }
            if (R < N) { D[R] -= x; pointUpdate(R, 0, D[R]); }
        } else {
            if (L == R) {
                cout << 1 << "\n";
                continue;
            }
            Node res = rangeQuery(L, R - 1);
            bool ans = false;
            if (type == 2) ans = !res.hasPos && !res.hasNeg;
            else if (type == 3) ans = res.hasPos && !res.hasNeg && !res.hasZero;
            else if (type == 4) ans = res.hasNeg && !res.hasPos && !res.hasZero;
            else if (type == 5) ans = res.good && res.hasPos && res.hasNeg && !res.hasZero;
            cout << (ans ? 1 : 0) << "\n";
        }
    }
    return 0;
}
