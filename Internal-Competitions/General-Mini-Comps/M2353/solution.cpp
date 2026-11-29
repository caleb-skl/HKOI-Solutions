// M2353 King's Conquest
//
// Kingdom i can be conquered when the current resources are at least
// D_i, and afterwards the resources change by R_i - D_i. For a fixed
// order the minimum initial resources follow from the segment values
// (s, m) = (total change, minimum initial resources): a single kingdom
// is (R_i - D_i, D_i), and concatenating A before B gives
// s = s_A + s_B, m = max(m_A, m_B - s_A). This combine is associative,
// so any ordered sequence folds into one pair.
//
// The optimal order (verified exhaustively against all permutations
// for small N) is: first the "positive" kingdoms with R_i >= D_i,
// sorted by D_i ascending; then the "negative" ones with R_i < D_i,
// sorted by R_i descending. Indeed, swapping an adjacent pair shows a
// positive kingdom never belongs after a negative one; among positives
// the smaller D_i goes first; and among negatives a, b the order a, b
// needs max(D_a, D_a + D_b - R_a), which is at most the swapped value
// whenever R_a >= R_b, because D_a + D_b - R_b >= D_a follows from
// D_b >= R_b. (Note the negative key is R_i itself, i.e. D_i plus the
// change R_i - D_i -- not D_i + R_i.)
//
// With point updates the order changes, so the kingdoms are kept in a
// treap keyed by (class, key, tie-break, index) -- positives keyed by
// D_i ascending, negatives by R_i descending -- where every subtree is
// augmented with its folded (sum, need) pair. init inserts all N
// kingdoms; update_info erases and reinserts one node. Both cost
// O(log N) expected, and the answer is the root's need.
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll NEG_INF = -(1LL << 60);

namespace {

struct Seg {
    ll sum;   // total change of the segment
    ll need;  // minimum initial resources for the segment
};

Seg combineSeg(const Seg& A, const Seg& B) {
    return {A.sum + B.sum, max(A.need, B.need - A.sum)};
}

int n_;
vector<int> R_, D_;        // current values per kingdom
vector<int> lc_, rc_;      // treap children (node id = kingdom index, -1 = null)
vector<int> prio_;
vector<Seg> seg_;          // folded pair of the subtree rooted at the node
int root_ = -1;
mt19937 rng_(chrono::steady_clock::now().time_since_epoch().count());

// Order key of a kingdom under its current values.
struct Key {
    int cls;   // 0 = positive (R >= D), 1 = negative
    ll k1;     // positives: D ascending; negatives: R descending (as -R)
    ll k2;     // positives: R descending (as -R); negatives: D ascending
    int idx;
};

Key keyOf(int i) {
    if (R_[i] >= D_[i]) return {0, D_[i], -(ll)R_[i], i};
    return {1, -(ll)R_[i], D_[i], i};
}

bool keyLess(const Key& a, const Key& b) {
    if (a.cls != b.cls) return a.cls < b.cls;
    if (a.k1 != b.k1) return a.k1 < b.k1;
    if (a.k2 != b.k2) return a.k2 < b.k2;
    return a.idx < b.idx;
}

Seg segOf(int t) { return t == -1 ? Seg{0, NEG_INF} : seg_[t]; }

void pull(int t) {
    Seg own{(ll)R_[t] - D_[t], D_[t]};
    seg_[t] = combineSeg(combineSeg(segOf(lc_[t]), own), segOf(rc_[t]));
}

int mergeTreap(int a, int b) {
    if (a == -1) return b;
    if (b == -1) return a;
    if (prio_[a] < prio_[b]) {
        rc_[a] = mergeTreap(rc_[a], b);
        pull(a);
        return a;
    }
    lc_[b] = mergeTreap(a, lc_[b]);
    pull(b);
    return b;
}

// Split: keys < k go to l, keys >= k go to r.
void splitTreap(int t, const Key& k, int& l, int& r) {
    if (t == -1) {
        l = r = -1;
        return;
    }
    if (keyLess(keyOf(t), k)) {
        splitTreap(rc_[t], k, rc_[t], r);
        l = t;
        pull(l);
    } else {
        splitTreap(lc_[t], k, l, lc_[t]);
        r = t;
        pull(r);
    }
}

int insertSplit(int root, int t) {
    int l, r;
    splitTreap(root, keyOf(t), l, r);
    lc_[t] = rc_[t] = -1;
    pull(t);
    return mergeTreap(mergeTreap(l, t), r);
}

int eraseKey(int root, const Key& k) {
    if (root == -1) return -1;
    Key rk = keyOf(root);
    if (rk.cls == k.cls && rk.k1 == k.k1 && rk.k2 == k.k2 && rk.idx == k.idx) {
        int res = mergeTreap(lc_[root], rc_[root]);
        lc_[root] = rc_[root] = -1;
        return res;
    }
    if (keyLess(k, rk)) lc_[root] = eraseKey(lc_[root], k);
    else rc_[root] = eraseKey(rc_[root], k);
    pull(root);
    return root;
}

}  // namespace

long long init(int N, vector<int> R, vector<int> D) {
    n_ = N;
    R_ = R;
    D_ = D;
    lc_.assign(N, -1);
    rc_.assign(N, -1);
    prio_.resize(N);
    seg_.assign(N, {0, NEG_INF});
    for (int i = 0; i < N; i++) prio_[i] = (int)rng_();
    root_ = -1;
    for (int i = 0; i < N; i++) root_ = insertSplit(root_, i);
    return seg_[root_].need;
}

long long update_info(int x, int r, int d) {
    root_ = eraseKey(root_, keyOf(x));
    R_[x] = r;
    D_[x] = d;
    root_ = insertSplit(root_, x);
    return seg_[root_].need;
}
