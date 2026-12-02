#include <bits/stdc++.h>
using namespace std;

// NP1723 phalanx. Each row (without its last cell) and the
// last column are sequences supporting erase-at-position and
// push-back. A sequence is an implicit treap whose nodes hold
// whole runs of the initial arrangement (start + step * t), so
// a row is created in O(1) however wide it is. Event (x, y):
// if y == m, rotate the last column at x; otherwise take the
// leaver from row x at y, move the last column's x-th element
// into row x, and append the leaver to the last column.

struct Node {
    int pr, sz, l, r, len, step;
    long long start;
};
vector<Node> t;
unsigned rngState = 20261202u;
inline unsigned nextPr() {
    rngState ^= rngState << 13;
    rngState ^= rngState >> 17;
    rngState ^= rngState << 5;
    return rngState;
}

inline int getSize(int v) { return v ? t[v].sz : 0; }
inline void upd(int v) {
    if (v) t[v].sz = t[v].len + getSize(t[v].l) + getSize(t[v].r);
}
inline int newNode(long long start, int step, int len) {
    Node nd;
    nd.pr = (int)nextPr();
    nd.sz = len;
    nd.l = nd.r = 0;
    nd.start = start;
    nd.step = step;
    nd.len = len;
    t.push_back(nd);
    return (int)t.size() - 1;
}

int mergeTreap(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (t[a].pr < t[b].pr) {
        t[a].r = mergeTreap(t[a].r, b);
        upd(a);
        return a;
    }
    t[b].l = mergeTreap(a, t[b].l);
    upd(b);
    return b;
}

// split first k elements of v into a, the rest into b
void split(int v, int k, int &a, int &b) {
    if (!v) { a = b = 0; return; }
    int leftSize = getSize(t[v].l);
    int segL = leftSize, segR = leftSize + t[v].len;
    if (k <= segL) {
        int nl;
        split(t[v].l, k, a, nl);
        t[v].l = nl;
        b = v;
        upd(b);
    } else if (k >= segR) {
        int nr;
        split(t[v].r, k - segR, nr, b);
        t[v].r = nr;
        a = v;
        upd(a);
    } else {
        int leftPart = k - segL;
        int rightPart = t[v].len - leftPart;
        long long st = t[v].start;
        int sp = t[v].step;
        int L = t[v].l, R = t[v].r;
        int ln = newNode(st, sp, leftPart);
        int rn = newNode(st + (long long)sp * leftPart, sp, rightPart);
        a = mergeTreap(L, ln);
        b = mergeTreap(rn, R);
    }
}

inline long long firstValue(int v) {
    while (t[v].l) v = t[v].l;
    return t[v].start;
}

long long eraseAt(int &root, int pos) {
    int A, M, C;
    split(root, pos - 1, A, M);
    split(M, 1, M, C);
    long long v = firstValue(M);
    root = mergeTreap(A, C);
    return v;
}

// fast input
struct FastIn {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx, size;
    FastIn() : idx(0), size(0) {}
    inline char getChar() {
        if (idx >= size) {
            size = fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
    template <typename T>
    bool nextInt(T &out) {
        char c;
        T sign = 1;
        T val = 0;
        c = getChar();
        if (!c) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = getChar();
            if (!c) return false;
        }
        if (c == '-') { sign = -1; c = getChar(); }
        for (; c >= '0' && c <= '9'; c = getChar()) val = val * 10 + (c - '0');
        out = val * sign;
        return true;
    }
} in;

int main() {
    freopen("phalanx.in", "r", stdin);
    freopen("phalanx.out", "w", stdout);
    long long n, m;
    int q;
    if (!in.nextInt(n)) return 0;
    in.nextInt(m);
    in.nextInt(q);
    t.reserve(3600000);
    t.push_back(Node());  // index 0 = null
    int colRoot = newNode(m, (int)m, (int)n);  // values m, 2m, ..., n*m
    vector<int> rowRoot((size_t)n + 1, -1);
    string out;
    out.reserve((size_t)q * 8);
    for (int i = 0; i < q; i++) {
        long long x, y;
        in.nextInt(x);
        in.nextInt(y);
        long long v;
        if (y == m) {
            v = eraseAt(colRoot, (int)x);
            colRoot = mergeTreap(colRoot, newNode(v, 0, 1));
        } else {
            int rr = rowRoot[(size_t)x];
            if (rr < 0) {
                rr = (m > 1) ? newNode((x - 1) * m + 1, 1, (int)(m - 1)) : 0;
            }
            v = eraseAt(rr, (int)y);
            long long w = eraseAt(colRoot, (int)x);
            rr = mergeTreap(rr, newNode(w, 0, 1));
            rowRoot[(size_t)x] = rr;
            colRoot = mergeTreap(colRoot, newNode(v, 0, 1));
        }
        out.append(to_string(v));
        out.push_back('\n');
    }
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
