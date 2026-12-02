// M2121 Add to Cart
//
// A ticket machine has two buttons: Button 1 adds 1 ticket to the cart,
// Button 2 adds X tickets. Customer i must reach exactly A_i tickets,
// starting from an empty cart, using as few presses as possible; then the
// cart empties. Choose the positive integer X minimising the total number
// of presses over all customers, and output the smallest such X.
//
// For a fixed X, customer i presses Button 2 exactly floor(A_i / X) times
// and Button 1 for the remainder: presses_i = floor(A_i/X) + (A_i mod X)
// = A_i - floor(A_i/X) * (X - 1). Hence, with S(X) = sum_i floor(A_i/X),
//     total(X) = sum_i A_i - (X - 1) * S(X),
// so minimising the total means maximising G(X) = (X - 1) * S(X).
//
// Two exact methods are implemented, chosen by input shape:
//
// 1. Grouping walk (few distinct values or small max A). S is a step
//    function; on an interval where S is constant, G is increasing, so a
//    maximiser is an interval right end R = min_i floor(A_i/floor(A_i/X)).
//    Walking these intervals costs O(#distinct S values x #distinct A).
//
// 2. Drop sweep (the general case). Let D(X) = S(X) - S(X+1)
//    = sum_i (floor(A_i/X) - floor(A_i/(X+1))). For one value v, the drop
//    is nonzero only at the right ends of the O(sqrt(v)) intervals on
//    which floor(v/X) is constant, so all drops over [1, maxA] are
//    generated value by value in O(sum sqrt(A_i)) total, accumulated into
//    X-blocks of 2^22 (bounded memory), while a sweep maintains S(X) and
//    evaluates G at every X. This avoids the walk's failure mode: for
//    random data the walk's step size is 1 for X up to ~sqrt(N x mean A)
//    (~10^7 steps of O(N) each), whereas the sweep's cost is independent
//    of how the breakpoints are distributed.
//
// Correctness was verified against brute force on thousands of small
// cases and against the walk on medium random cases. See README.md for
// measured performance, including the adversarial full-size case.

#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    vector<int64> A(N);
    int64 mx = 0, sumA = 0;
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        mx = max(mx, A[i]);
        sumA += A[i];
    }
    sort(A.begin(), A.end());
    // Distinct values with multiplicities.
    vector<int64> val;
    vector<int64> cnt;
    for (int i = 0; i < N; ) {
        int j = i;
        while (j < N && A[j] == A[i]) ++j;
        val.push_back(A[i]);
        cnt.push_back(j - i);
        i = j;
    }
    const int64 U = (int64)val.size();

    int64 bestG = 0;   // G(1) = 0
    int64 bestX = 1;

    // Estimated cost of the drop sweep: sum over distinct v of 2*sqrt(v).
    long double estBulk = 0;
    for (int64 v : val) estBulk += 2.0L * sqrt((long double)v);
    const bool useBulk = estBulk > 4e8L && mx > 4000;

    if (!useBulk) {
        // ---- Method 1: grouping walk over distinct values ----
        int64 X = 1;
        while (X <= mx) {
            i128 S = 0;
            int64 R = mx;
            for (int64 t = 0; t < U; ++t) {
                int64 q = val[t] / X;
                if (q > 0) {
                    S += (i128)q * cnt[t];
                    int64 r = val[t] / q;
                    if (r < R) R = r;
                }
            }
            i128 G = (i128)(R - 1) * S;
            if (G > bestG) { bestG = (int64)G; bestX = R; }
            X = R + 1;
        }
        cout << bestX << '\n';
        return 0;
    }

    // ---- Method 2: drop sweep in X-blocks ----
    const int64 BX = 1 << 22;
    vector<int64> D(BX);
    int64 S = sumA;  // S(1)
    for (int64 L = 1; L <= mx; ) {
        int64 R = min(L + BX, mx + 1);  // block is [L, R)
        fill(D.begin(), D.begin() + (R - L), 0);
        // Generate every drop event with position in [L, R).
        for (int64 t = 0; t < U; ++t) {
            int64 v = val[t];
            if (v < L) continue;  // all of v's drops are at positions <= v
            int64 c = cnt[t];
            int64 l = L;
            int64 q = v / l;
            while (true) {
                int64 r = v / q;  // floor(v/.) == q on [l, r]
                if (r >= R) break;
                if (r >= v) {  // r == v: last interval, quotient drops to 0
                    D[r - L] += c * q;
                    break;
                }
                int64 qn = v / (r + 1);
                D[r - L] += c * (q - qn);
                l = r + 1;
                q = qn;
            }
        }
        // Sweep the block, maintaining S(X) and maximising G(X).
        for (int64 X = L; X < R; ++X) {
            i128 G = (i128)(X - 1) * (i128)S;
            if (G > bestG) { bestG = (int64)G; bestX = X; }
            S -= D[X - L];
        }
        L = R;
    }

    cout << bestX << '\n';
    return 0;
}
