// M1514 Snow White's Shuffling
// Deck operations: push a card on top; move the K-th card from the top
// to the top; query the y-th card from the top. Implicit treap keyed by
// position from the top, with split/merge in O(log n) per operation.
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int pr;
    int val;
    int sz;
    Node *l, *r;
    Node(int v, int p) : pr(p), val(v), sz(1), l(nullptr), r(nullptr) {}
};
static int getSize(Node* t) { return t ? t->sz : 0; }
static void upd(Node* t) { if (t) t->sz = 1 + getSize(t->l) + getSize(t->r); }
// split first k nodes into a
static void split(Node* t, int k, Node*& a, Node*& b) {
    if (!t) { a = b = nullptr; return; }
    if (getSize(t->l) >= k) {
        split(t->l, k, a, t->l);
        b = t; upd(b);
    } else {
        split(t->r, k - getSize(t->l) - 1, t->r, b);
        a = t; upd(a);
    }
}
static Node* merge(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->pr < b->pr) {
        a->r = merge(a->r, b);
        upd(a); return a;
    }
    b->l = merge(a, b->l);
    upd(b); return b;
}
static int kth(Node* t, int k) { // 0-indexed
    while (t) {
        int ls = getSize(t->l);
        if (k == ls) return t->val;
        if (k < ls) t = t->l;
        else { k -= ls + 1; t = t->r; }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M;
    long long K;
    if (!(cin >> M >> K)) return 0;
    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
    Node* root = nullptr;
    string out;
    for (int i = 0; i < M; i++) {
        int c; cin >> c;
        if (c == 1) {
            int x; cin >> x;
            root = merge(new Node(x, (int)rng()), root);
        } else if (c == 2) {
            long long sz = getSize(root);
            if (K >= 1 && K <= sz) {
                Node *a, *b, *rest;
                split(root, (int)K - 1, a, rest);
                split(rest, 1, b, rest);
                root = merge(b, merge(a, rest));
            }
        } else {
            long long y; cin >> y;
            out += to_string(kth(root, (int)y - 1));
            out += '\n';
        }
    }
    cout << out;
    return 0;
}
