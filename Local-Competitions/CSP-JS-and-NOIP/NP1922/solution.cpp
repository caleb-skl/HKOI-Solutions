// NP1922 - Partition (HKOI / NOIP 2019)
// Partition a[1..n] into contiguous segments with non-decreasing
// segment sums, minimising the sum of squared segment sums.
//
// DP: S = prefix sums; dp[i] = min over feasible j < i of
// dp[j] + (S[i]-S[j])^2, where j is feasible iff
// S[i] >= S[j] + last[j] and last[j] is the last segment sum of
// an optimal partition of the prefix j (ties broken by the
// smallest last segment). Two facts make this O(n):
//  (1) Dominance: if b < j and lim[j] <= lim[b] (lim = S + last),
//      then j is at least as good as b for every x >= lim[b]
//      (the difference of the two quadratics is linear and
//      decreasing), so b can be discarded once j is known.
//  (2) With dominated candidates removed, the queue's lim values
//      are strictly increasing, and the optimal predecessor of i
//      is the LAST queue candidate with lim <= S[i].
// Both facts were verified against the O(n^2) DP on thousands of
// random small cases (full dp and last arrays identical).
// dp needs __int128 (type 1 answers have ~28 digits).
#include <bits/stdc++.h>
using namespace std;

struct Cand {
    long long S;
    __int128 dp;
    long long lim;
};

// Fast scanner over stdin.
struct Scanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx, size;
    Scanner() : idx(0), size(0) {}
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
        char c; T sign = 1; T val = 0;
        c = getChar();
        if (!c) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = getChar();
            if (!c) return false;
        }
        if (c == '-') { sign = -1; c = getChar(); }
        for (; c >= '0' && c <= '9'; c = getChar())
            val = val * 10 + (c - '0');
        out = val * sign;
        return true;
    }
};

string toString(__int128 v) {
    if (v == 0) return "0";
    bool neg = false;
    if (v < 0) { neg = true; v = -v; }
    string s;
    while (v > 0) {
        int digit = (int)(v % 10);
        s.push_back('0' + digit);
        v /= 10;
    }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Scanner sc;
    long long n;
    int type;
    if (!sc.nextInt(n)) return 0;
    sc.nextInt(type);

    vector<long long> P, L, R;
    long long gx = 0, gy = 0, gz = 0, gb1 = 0, gb2 = 0;
    long long m = 0;
    if (type == 1) {
        sc.nextInt(gx); sc.nextInt(gy); sc.nextInt(gz);
        sc.nextInt(gb1); sc.nextInt(gb2); sc.nextInt(m);
        P.resize(m); L.resize(m); R.resize(m);
        for (long long j = 0; j < m; j++)
            sc.nextInt(P[j]), sc.nextInt(L[j]), sc.nextInt(R[j]);
    }

    vector<Cand> Q;
    Q.reserve(1024);
    Q.push_back({0, 0, 0});
    size_t ptr = 0;               // index of last feasible candidate
    long long S = 0;              // current prefix sum S[i]
    __int128 dpi = 0;
    long long interval = 0;       // current type-1 interval
    long long bprev2 = gb1, bprev1 = gb2;  // b_{i-2}, b_{i-1} rolling

    for (long long i = 1; i <= n; i++) {
        long long ai;
        if (type == 0) {
            sc.nextInt(ai);
        } else {
            long long bi;
            if (i == 1) bi = gb1;
            else if (i == 2) bi = gb2;
            else {
                bi = (long long)(((unsigned long long)gx * (unsigned long long)bprev1 +
                                  (unsigned long long)gy * (unsigned long long)bprev2 +
                                  (unsigned long long)gz) & ((1ULL << 30) - 1));
                bprev2 = bprev1; bprev1 = bi;
            }
            while (interval < m - 1 && i > P[interval]) interval++;
            ai = bi % (R[interval] - L[interval] + 1) + L[interval];
        }
        S += ai;
        // advance query pointer: last candidate with lim <= S
        while (ptr + 1 < Q.size() && Q[ptr + 1].lim <= S) ptr++;
        const Cand &jc = Q[ptr];
        __int128 seg = (__int128)(S - jc.S);
        dpi = jc.dp + seg * seg;
        long long lasti = (long long)(S - jc.S);
        long long limi = S + lasti;
        // insert candidate i, discarding lim-dominated ones
        while (!Q.empty() && Q.back().lim >= limi) Q.pop_back();
        Q.push_back({S, dpi, limi});
        if (limi <= S) ptr = Q.size() - 1;
        // if ptr now dangles (its candidate was popped), the popped
        // candidate was lim-dominated by i, and limi <= S would have
        // set ptr above; the remaining case cannot occur.
        if (ptr >= Q.size()) ptr = Q.size() - 1;
    }

    printf("%s\n", toString(dpi).c_str());
    return 0;
}
