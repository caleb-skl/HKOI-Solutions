// M1804 Programmer's Dream
// Gambler's ruin: P_x = a P_{x-1} + b P_{x+1} with
// a = p/q (left), b = (q-p)/q (right), P_0 = 1, P_N = 0.
// The characteristic roots are 1 and s = a/b = p/(q-p),
// giving P_X = (s^X - s^N) / (1 - s^N); for s = 1 the
// limit is (N - X)/N.  With s = u/v in lowest terms,
// P_X = |u^X v^{N-X} - u^N| / |v^N - u^N|, reduced.
// All powers are at most 50^10 < 10^17, fitting in int64.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int64 ipow(int64 b, int e) {
    int64 r = 1;
    while (e--) r *= b;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Q;
    if (!(cin >> Q)) return 0;
    while (Q--) {
        int64 N, X, p, q;
        cin >> N >> X >> p >> q;
        int64 A, B;
        if (p == 0) { A = 0; B = 1; }
        else if (p == q) { A = 1; B = 1; }
        else if (2 * p == q) {
            A = N - X; B = N;
            int64 g = std::gcd(A, B);
            A /= g; B /= g;
        } else {
            int64 g = std::gcd(p, q - p);
            int64 u = p / g, v = (q - p) / g;
            int64 num = ipow(u, (int)X) * ipow(v, (int)(N - X)) - ipow(u, (int)N);
            int64 den = ipow(v, (int)N) - ipow(u, (int)N);
            if (num < 0) num = -num;
            if (den < 0) den = -den;
            int64 gg = std::gcd(num, den);
            A = num / gg; B = den / gg;
        }
        cout << A << ' ' << B << "\n";
    }
    return 0;
}
