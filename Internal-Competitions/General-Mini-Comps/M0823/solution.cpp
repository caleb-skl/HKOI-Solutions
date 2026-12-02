// M0823 Bipartite Numbers
// A bipartite number consists of m >= 1 copies of a digit
// s (1..9) followed by n >= 1 copies of a different digit t.
// Given the public key P (1..99999), find the smallest
// bipartite number B > P that is a multiple of P, and print
// "P: m s n t".
//
// B = s * R_m * 10^n + t * R_n with R_k = (10^k - 1) / 9, so
// with R_k and 10^k known modulo P, each (m, n, s) leaves a
// linear congruence for t in 0..9, solved in O(1).  Lengths
// L = m + n are tried in increasing order; within a length all
// valid (m, s, t) are collected and the smallest digit string
// wins (equal lengths compare lexicographically).  A solution
// always exists (a repunit multiple of the part of P coprime
// to 10, padded with zeros), and in practice the pigeonhole
// density of residues keeps L small; the cap is generous.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 P;
    if (!(cin >> P)) return 0;
    string pStr = to_string(P);
    int pLen = (int)pStr.size();
    const int CAP = 10000;
    vector<i64> R(CAP + 1, 0), pw(CAP + 1, 0);
    pw[0] = 1 % P;
    for (int i = 1; i <= CAP; i++) {
        R[i] = (R[i - 1] * 10 + 1) % P;
        pw[i] = (pw[i - 1] * 10) % P;
    }
    for (int L = 2; L <= CAP; L++) {
        string bestStr;
        tuple<int, int, int, int> best{0, 0, 0, 0};
        bool found = false;
        for (int m = 1; m < L; m++) {
            int n = L - m;
            i64 Rn = R[n];
            i64 g = std::gcd(Rn, P);
            i64 step = P / g;
            for (int s = 1; s <= 9; s++) {
                i64 A = (i64)s * R[m] % P * pw[n] % P; // s * R_m * 10^n mod P
                i64 need = (P - A) % P;                // t * R_n = need (mod P)
                if (need % g != 0) continue;
                // solve (Rn/g) * t = need/g (mod step)
                i64 t0;
                if (step == 1) {
                    t0 = 0;
                } else {
                    // inverse of Rn/g modulo step (coprime by construction)
                    i64 aa = (Rn / g) % step, bb = step, xa = 1, xb = 0;
                    while (bb) {
                        i64 q = aa / bb;
                        tie(aa, bb) = make_pair(bb, aa - q * bb);
                        tie(xa, xb) = make_pair(xb, xa - q * xb);
                    }
                    i64 inv = (xa % step + step) % step;
                    t0 = (__int128)(need / g) * inv % step;
                }
                for (i64 t = t0; t <= 9; t += step) {
                    if (t == s) continue;
                    string cand;
                    cand.append(m, char('0' + s));
                    cand.append(n, char('0' + (int)t));
                    if (L == pLen && cand <= pStr) continue; // must be > P
                    if (!found || cand < bestStr) {
                        found = true;
                        bestStr = cand;
                        best = {m, s, n, (int)t};
                    }
                }
            }
        }
        if (found) {
            auto [m, s, n, t] = best;
            cout << P << ": " << m << ' ' << s << ' ' << n << ' ' << t << "\n";
            return 0;
        }
    }
    return 0;
}
