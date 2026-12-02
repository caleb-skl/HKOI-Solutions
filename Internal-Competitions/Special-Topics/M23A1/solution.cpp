// M23A1 The Great Wilderness Calculation.
// The program reads a task number (1..10) and prints a
// computational-node program for it. Node lines are emitted
// through a tiny builder that tracks 1-based node indices.
//
// Shared trick (tasks 3, 6, 7, 10): the S node (sigmoid) is a
// comparator. Inputs to it are arranged to be a half-integer
// multiple bounded away from 0 (gap >= 0.5), then scaled by
// 2^8, so s() returns 0 or 1 with error <= e^-128 ~ 10^-56,
// far inside the 10^-9 tolerance, and no P node is needed.
// Bit extraction (tasks 6, 7) processes the remainder from
// the top bit down: bit_i = s(2^8 * (rem - 2^i + 0.5)), then
// rem -= bit_i * 2^i (the last update is skipped).
#include <bits/stdc++.h>
using namespace std;

struct Builder {
    vector<string> lines;
    int emit(const string& s) { lines.push_back(s); return (int)lines.size(); }
    int I() { return emit("I"); }
    int O(int i) { return emit("O " + to_string(i)); }
    int add(int i, int j) { return emit("+ " + to_string(i) + " " + to_string(j)); }
    int addc(int i, const string& c) { return emit("C " + to_string(i) + " " + c); }
    int neg(int i) { return emit("- " + to_string(i)); }
    int shl(int i, int k) { return emit("< " + to_string(i) + " " + to_string(k)); }
    int shr(int i, int k) { return emit("> " + to_string(i) + " " + to_string(k)); }
    int sig(int i) { return emit("S " + to_string(i)); }
    int cmp(int i, int j) { return emit("P " + to_string(i) + " " + to_string(j)); }
    int mx(int i, int j) { return emit("M " + to_string(i) + " " + to_string(j)); }
    int mul(int i, int j) { return emit("* " + to_string(i) + " " + to_string(j)); }
};

// decimal literal for -(2^i) + 0.5, i.e. -(2^i - 0.5)
static string negPow2mHalf(int i) {
    long long p = 1LL << i; // i <= 31 here
    return "-" + to_string(p - 1) + ".5";
}

// Extract bits of the integer held in node `rem` (value < 2^32),
// from bit `hi` down to 0, using the sigmoid comparator.
// Returns the bit nodes (bit_hi first). `rem` is consumed.
static vector<int> extractBits(Builder& B, int rem, int hi) {
    vector<int> bits;
    for (int i = hi; i >= 0; i--) {
        int d = B.addc(rem, negPow2mHalf(i));   // rem - 2^i + 0.5
        int s = B.shl(d, 8);                    // * 256
        int bit = B.sig(s);                     // ~0 or ~1
        bits.push_back(bit);
        if (i > 0) {
            int bp = B.shl(bit, i);             // bit * 2^i
            int nb = B.neg(bp);
            rem = B.add(rem, nb);               // rem -= bit * 2^i
        }
    }
    return bits;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    Builder B;
    if (t == 1) {
        int a = B.I(), b = B.I();
        int s = B.add(a, b);
        int d = B.shl(s, 1);
        int n = B.neg(d);
        B.O(n);                                 // -2a - 2b, 6 nodes
    } else if (t == 2) {
        int a = B.I();
        int a16 = B.shl(a, 4);
        int a17 = B.add(a16, a);
        int na = B.neg(a17);
        int s = B.sig(na);                      // s(-17a) = 1 / (1 + e^{17a})
        B.O(s);                                 // 6 nodes
    } else if (t == 3) {
        int a = B.I();
        int big = B.shl(a, 35);                 // |256... * a| >= 34 for a != 0
        int s = B.sig(big);                     // 0, 1/2 or 1 (exact at a = 0)
        int d = B.shl(s, 1);
        int r = B.addc(d, "-1");                // 2s - 1 = sign(a)
        B.O(r);                                 // 6 nodes
    } else if (t == 4) {
        int a = B.I();
        int na = B.neg(a);
        int m = B.mx(a, na);                    // |a| = max(a, -a)
        B.O(m);                                 // 4 nodes (M type: -4)
    } else if (t == 5) {
        vector<int> a(32);
        for (int i = 0; i < 32; i++) a[i] = B.I();
        int v = a[0];
        for (int i = 1; i < 32; i++) {
            int d = B.shl(v, 1);
            v = B.add(d, a[i]);
        }
        B.O(v);                                 // 95 nodes
    } else if (t == 6) {
        int a = B.I();
        vector<int> bits = extractBits(B, a, 31);
        for (int bit : bits) B.O(bit);          // 224 nodes (P-free)
    } else if (t == 7) {
        int a = B.I(), b = B.I();
        vector<int> ba = extractBits(B, a, 31);
        vector<int> bb = extractBits(B, b, 31);
        vector<int> xb(32);
        for (int i = 0; i < 32; i++) {
            int pr = B.mul(ba[i], bb[i]);       // ba * bb
            int pr2 = B.shl(pr, 1);             // 2 ba bb
            int npr = B.neg(pr2);
            int sm = B.add(ba[i], bb[i]);
            xb[i] = B.add(sm, npr);             // ba + bb - 2 ba bb = xor
        }
        int v = xb[0];
        for (int i = 1; i < 32; i++) {
            int d = B.shl(v, 1);
            v = B.add(d, xb[i]);
        }
        B.O(v);                                 // ~601 nodes (* type: -4)
    } else if (t == 8) {
        int a = B.I();
        int a2 = B.mul(a, a);
        int a4 = B.mul(a2, a2);
        int a8 = B.mul(a4, a4);
        int a10 = B.mul(a8, a2);
        B.O(a10);                               // 6 nodes (* type: -4)
    } else if (t == 9) {
        const int n = 16;
        vector<int> v(n);
        for (int i = 0; i < n; i++) v[i] = B.I();
        // Batcher odd-even mergesort network (63 comparators)
        function<void(int, int, int)> merge = [&](int lo, int len, int r) {
            int step = r * 2;
            if (step < len) {
                merge(lo, len, step);
                merge(lo + r, len, step);
                for (int i = lo + r; i + r < lo + len; i += step) {
                    int x = v[i], y = v[i + r];
                    int mxn = B.mx(x, y);
                    int sm = B.add(x, y);
                    int nm = B.neg(mxn);
                    int mn = B.add(sm, nm);     // min = x + y - max
                    v[i] = mn; v[i + r] = mxn;
                }
            } else {
                int x = v[lo], y = v[lo + r];
                int mxn = B.mx(x, y);
                int sm = B.add(x, y);
                int nm = B.neg(mxn);
                int mn = B.add(sm, nm);
                v[lo] = mn; v[lo + r] = mxn;
            }
        };
        function<void(int, int)> sort = [&](int lo, int len) {
            if (len > 1) {
                int m = len / 2;
                sort(lo, m);
                sort(lo + m, m);
                merge(lo, len, 1);
            }
        };
        sort(0, n);
        for (int i = 0; i < n; i++) B.O(v[i]);  // 284 nodes (M type: -4)
    } else if (t == 10) {
        int a = B.I(), b = B.I(), m = B.I();
        int rem = B.mul(a, b);                  // a * b < 2^64
        for (int i = 63; i >= 0; i--) {
            int ti = B.shl(m, i);               // m * 2^i
            int nti = B.neg(ti);
            int d = B.add(rem, nti);            // rem - m * 2^i
            int dc = B.addc(d, "0.5");          // + 0.5 (gap argument)
            int sh = B.shl(dc, 8);
            int bit = B.sig(sh);                // 1 iff rem >= m * 2^i
            int pr = B.mul(bit, ti);
            int npr = B.neg(pr);
            rem = B.add(rem, npr);              // rem -= bit * m * 2^i
        }
        B.O(rem);                               // 581 nodes (* type: -4)
    }
    for (auto& s : B.lines) cout << s << '\n';
    return 0;
}
