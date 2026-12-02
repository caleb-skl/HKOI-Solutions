// M1842 Another RMQ
// Median of A[l..r] = the floor((k+1)/2)-th smallest, k = r-l+1.
// Persistent segment tree over compressed values: root[i] is the
// multiset A[1..i]; the k-th smallest in the difference of two roots
// answers each query in O(log N).
#include <bits/stdc++.h>
using namespace std;

struct PST {
    struct Node { int l = 0, r = 0, cnt = 0; };
    vector<Node> t;
    PST(int n = 0) { t.reserve(20 * max(1, n)); t.push_back(Node()); }
    int update(int prev, int tl, int tr, int pos) {
        int cur = (int)t.size();
        t.push_back(t[prev]);
        t[cur].cnt = t[prev].cnt + 1;
        if (tl != tr) {
            int tm = (tl + tr) / 2;
            if (pos <= tm) t[cur].l = update(t[prev].l, tl, tm, pos);
            else t[cur].r = update(t[prev].r, tm + 1, tr, pos);
        }
        return cur;
    }
    int kth(int leftRoot, int rightRoot, int tl, int tr, int k) const {
        if (tl == tr) return tl;
        int tm = (tl + tr) / 2;
        int cntLeft = t[t[rightRoot].l].cnt - t[t[leftRoot].l].cnt;
        if (k <= cntLeft) return kth(t[leftRoot].l, t[rightRoot].l, tl, tm, k);
        return kth(t[leftRoot].r, t[rightRoot].r, tm + 1, tr, k - cntLeft);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<int> A(N + 1);
    vector<int> vals;
    vals.reserve(N);
    for (int i = 1; i <= N; i++) { cin >> A[i]; vals.push_back(A[i]); }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int V = (int)vals.size();
    PST pst(N);
    vector<int> root(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        int pos = lower_bound(vals.begin(), vals.end(), A[i]) - vals.begin() + 1;
        root[i] = pst.update(root[i - 1], 1, V, pos);
    }
    while (Q--) {
        int l, r;
        cin >> l >> r;
        int k = (r - l + 2) / 2; // floor((len+1)/2)
        int idx = pst.kth(root[l - 1], root[r], 1, V, k);
        cout << vals[idx - 1] << '\n';
    }
    return 0;
}
