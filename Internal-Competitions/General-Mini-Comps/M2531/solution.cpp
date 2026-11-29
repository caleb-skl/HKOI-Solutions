#include <bits/stdc++.h>
using namespace std;

// M2531 Fuzzy Sorting (C++20 function task).
// fuzzysort(N, A, D): insert A_0..A_{N-1} one by one into B; A_i goes
// immediately before the first element of B that is >= A_i - D_i, or at
// the end if there is none. B is kept in an implicit treap keyed by
// position, with subtree maximum; finding the first position whose
// value reaches the threshold and inserting there are both O(log N).

struct Node {
    long long val, mx;
    int pr, sz;
    Node *l, *r;
    Node(long long v, int p): val(v), mx(v), pr(p), sz(1), l(nullptr), r(nullptr) {}
};
int sz(Node* t) { return t ? t->sz : 0; }
long long mx(Node* t) { return t ? t->mx : LLONG_MIN; }
void upd(Node* t) { if (t) { t->sz = 1 + sz(t->l) + sz(t->r); t->mx = max(t->val, max(mx(t->l), mx(t->r))); } }
// split by count: first k nodes go to L
void split(Node* t, int k, Node* &L, Node* &R) {
    if (!t) { L = R = nullptr; return; }
    if (sz(t->l) >= k) { split(t->l, k, L, t->l); R = t; upd(R); }
    else { split(t->r, k - sz(t->l) - 1, t->r, R); L = t; upd(L); }
}
Node* merge(Node* L, Node* R) {
    if (!L) return R;
    if (!R) return L;
    if (L->pr < R->pr) { L->r = merge(L->r, R); upd(L); return L; }
    R->l = merge(L, R->l); upd(R); return R;
}
// first index whose value >= thr, or size if none
int first_ge(Node* t, long long thr) {
    if (!t || t->mx < thr) return sz(t);
    if (t->l && t->l->mx >= thr) return first_ge(t->l, thr);
    if (t->val >= thr) return sz(t->l);
    return sz(t->l) + 1 + first_ge(t->r, thr);
}
void inorder(Node* t, vector<long long> &out) {
    if (!t) return;
    inorder(t->l, out); out.push_back(t->val); inorder(t->r, out);
}

vector<long long> fuzzysort(int N, vector<long long> A, vector<long long> D) {
    mt19937 rng(20261129);
    Node* root = nullptr;
    for (int i = 0; i < N; i++) {
        long long thr = A[i] - D[i];
        int pos = first_ge(root, thr);
        Node *L, *R;
        split(root, pos, L, R);
        root = merge(merge(L, new Node(A[i], (int)rng())), R);
    }
    vector<long long> out;
    out.reserve(N);
    inorder(root, out);
    return out;
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> A(N), D(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    for (int i = 0; i < N; i++) cin >> D[i];
    vector<long long> B = fuzzysort(N, A, D);
    for (int i = 0; i < N; i++) {
        if (i) cout << ' ';
        cout << B[i];
    }
    cout << "\n";
    return 0;
}
#endif
