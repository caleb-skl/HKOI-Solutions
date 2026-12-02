#include <bits/stdc++.h>
using namespace std;

// T253 Peaceful Pirate Pairs
// Static "candidate pairs": consecutive ships in one row with no island of
// that row strictly between them. A pair (a,b), a<b, is an active conflict
// iff no barrier column lies strictly between a and b.
// Maintain the number of uncovered pairs under barrier insert/delete.
// Inserting barrier c with current neighbours L < c < R newly covers exactly
// the pairs with L <= a < c < b <= R (symmetrically for removal), counted by
// a persistent segment tree over b, built on the pairs sorted by a.

namespace pst {
struct Node { int l = 0, r = 0, sum = 0; };
vector<Node> seg;
int update(int prev, int tl, int tr, int pos) {
    int cur = (int)seg.size();
    seg.push_back(seg[prev]);
    seg[cur].sum = seg[prev].sum + 1;
    if (tl != tr) {
        int tm = (tl + tr) / 2;
        if (pos <= tm) seg[cur].l = update(seg[prev].l, tl, tm, pos);
        else seg[cur].r = update(seg[prev].r, tm + 1, tr, pos);
    }
    return cur;
}
int query(int node, int tl, int tr, int l, int r) {
    if (node == 0 || l > r) return 0;
    if (l == tl && r == tr) return seg[node].sum;
    int tm = (tl + tr) / 2;
    return query(seg[node].l, tl, tm, l, min(r, tm)) +
           query(seg[node].r, tm + 1, tr, max(l, tm + 1), r);
}
} // namespace pst

std::vector<bool> solve(int N, int K, std::vector<int> A, std::vector<int> B, int M,
                        std::vector<int> X, std::vector<int> Y, int Q,
                        std::vector<int> T, std::vector<int> C) {
    (void)N;
    // Islands grouped by row.
    unordered_map<int, vector<int>> islByRow;
    islByRow.reserve(K * 2 + 1);
    for (int i = 0; i < K; i++) islByRow[A[i]].push_back(B[i]);
    for (auto &kv : islByRow) {
        auto &v = kv.second;
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
    }
    // Ships grouped by row.
    unordered_map<int, vector<int>> shipByRow;
    shipByRow.reserve(M * 2 + 1);
    for (int i = 0; i < M; i++) shipByRow[X[i]].push_back(Y[i]);

    // Build candidate pairs (a, b).
    vector<pair<int,int>> pairs;
    pairs.reserve(M);
    vector<int> emptyVec;
    for (auto &kv : shipByRow) {
        auto &cols = kv.second;
        sort(cols.begin(), cols.end());
        cols.erase(unique(cols.begin(), cols.end()), cols.end());
        auto it = islByRow.find(kv.first);
        const vector<int> &isl = (it == islByRow.end() ? emptyVec : it->second);
        for (size_t i = 0; i + 1 < cols.size(); i++) {
            int a = cols[i], b = cols[i + 1];
            // Island strictly between a and b in this row?
            auto itr = lower_bound(isl.begin(), isl.end(), a + 1);
            if (itr != isl.end() && *itr < b) continue;
            pairs.emplace_back(a, b);
        }
    }

    const int P = (int)pairs.size();
    vector<int> allB;
    allB.reserve(P);
    for (auto &pr : pairs) allB.push_back(pr.second);
    sort(allB.begin(), allB.end());
    allB.erase(unique(allB.begin(), allB.end()), allB.end());
    const int nb = (int)allB.size();

    sort(pairs.begin(), pairs.end()); // by a, then b
    vector<int> sortedA(P);
    vector<int> roots(P + 1, 0);
    pst::seg.reserve((size_t)max(1, P) * 20);
    pst::seg.push_back(pst::Node()); // node 0 = null
    for (int i = 0; i < P; i++) {
        sortedA[i] = pairs[i].first;
        int bIdx = lower_bound(allB.begin(), allB.end(), pairs[i].second) - allB.begin();
        roots[i + 1] = pst::update(roots[i], 0, nb - 1, bIdx);
    }

    // Count pairs with aLo <= a < c and c < b <= bHi.
    auto rectCount = [&](int aLo, int c, int bHi) -> long long {
        if (P == 0) return 0;
        int lo = lower_bound(allB.begin(), allB.end(), c + 1) - allB.begin();
        int hi = upper_bound(allB.begin(), allB.end(), bHi) - allB.begin() - 1;
        if (lo > hi) return 0;
        int cntA = upper_bound(sortedA.begin(), sortedA.end(), c - 1) - sortedA.begin();
        int cntB = upper_bound(sortedA.begin(), sortedA.end(), aLo - 1) - sortedA.begin();
        long long res = pst::query(roots[cntA], 0, nb - 1, lo, hi)
                      - pst::query(roots[cntB], 0, nb - 1, lo, hi);
        return res;
    };

    const int NEG = -1;          // a >= 0 always, so aLo = -1 excludes nothing
    const int POS = INT_MAX;     // bHi cap
    long long uncovered = P;
    set<int> barriers;
    vector<bool> ans(Q);
    for (int i = 0; i < Q; i++) {
        int c = C[i];
        if (T[i] == 1) { // insert barrier at c
            auto it = barriers.lower_bound(c);
            int R = (it == barriers.end() ? POS : *it);
            int L = NEG;
            if (it != barriers.begin()) { auto it2 = it; --it2; L = *it2; }
            uncovered -= rectCount(L, c, R);
            barriers.insert(c);
        } else { // remove barrier at c
            barriers.erase(c);
            auto it = barriers.lower_bound(c);
            int R = (it == barriers.end() ? POS : *it);
            int L = NEG;
            if (it != barriers.begin()) { auto it2 = it; --it2; L = *it2; }
            uncovered += rectCount(L, c, R);
        }
        ans[i] = (uncovered == 0);
    }
    return ans;
}
