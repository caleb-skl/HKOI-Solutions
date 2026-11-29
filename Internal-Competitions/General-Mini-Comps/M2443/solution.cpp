#include <bits/stdc++.h>
using namespace std;

// M2443 Divisible Number. Digits are 0..8 (no 9), no leading zero,
// and every prefix whose last digit d is non-zero must be divisible
// by d. While scanning left to right only the prefix value matters:
// the next digit d is allowed iff d == 0 or (10 * prefix) % d == 0,
// and the new prefix is 10 * prefix + d. Both the test and the new
// value depend only on the prefix modulo 84 (because 10 * 84 = 840
// is a multiple of every d in 1..8), so the count is a walk on an
// 84-state automaton. The transition matrix is exponentiated once
// per input file (the modulus M is fixed per file) and applied to
// the initial vector for each query N.

const int S = 84;
using Matrix = array<array<int, S>, S>;
using Vec = array<long long, S>;
long long MOD;

Matrix mulMat(const Matrix &a, const Matrix &b) {
    Matrix c{};
    for (int i = 0; i < S; i++) c[i].fill(0);
    for (int i = 0; i < S; i++)
        for (int k = 0; k < S; k++) if (a[i][k]) {
            long long aik = a[i][k];
            for (int j = 0; j < S; j++) if (b[k][j]) {
                c[i][j] = (c[i][j] + aik * b[k][j]) % MOD;
            }
        }
    return c;
}
Vec mulVecMat(const Vec &v, const Matrix &a) {
    Vec w{};
    w.fill(0);
    for (int i = 0; i < S; i++) if (v[i])
        for (int j = 0; j < S; j++) if (a[i][j]) {
            w[j] = (w[j] + v[i] * a[i][j]) % MOD;
        }
    return w;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ifstream in("divisible.in");
    ofstream out("divisible.out");
    istream &is = in.good() ? (istream &)in : (istream &)cin;
    ostream &os = in.good() ? (ostream &)out : (ostream &)cout;
    int Q;
    long long modIn;
    if (!(is >> Q >> modIn)) return 0;
    MOD = modIn;
    vector<long long> Ns(Q);
    long long maxN = 0;
    for (int i = 0; i < Q; i++) { is >> Ns[i]; maxN = max(maxN, Ns[i]); }
    // transition matrix A[from][to]
    Matrix A{};
    for (int i = 0; i < S; i++) A[i].fill(0);
    for (int s = 0; s < S; s++)
        for (int d = 0; d <= 8; d++) {
            if (d != 0 && (10 * s) % d != 0) continue;
            A[s][(10 * s + d) % S] = (A[s][(10 * s + d) % S] + 1) % (int)min<long long>(MOD, INT_MAX);
        }
    // powers A^(2^j)
    vector<Matrix> pw;
    pw.push_back(A);
    for (int j = 1; (1LL << j) <= maxN; j++) pw.push_back(mulMat(pw[j - 1], pw[j - 1]));
    // initial vector: one-digit prefixes 0..8 (the number 0 counts for N = 1;
    // for N >= 2 the leading digit is 1..8 and the 0-branch dies immediately
    // because a second digit would make a leading zero, which the automaton
    // must exclude: handle by starting N >= 2 from digits 1..8 only.)
    for (int qi = 0; qi < Q; qi++) {
        long long n = Ns[qi];
        Vec v{};
        v.fill(0);
        if (n == 1) {
            os << (9 % MOD) << "\n";
            continue;
        }
        for (int d = 1; d <= 8; d++) v[d % S] = (v[d % S] + 1) % MOD;
        long long e = n - 1;
        int j = 0;
        while (e) {
            if (e & 1) v = mulVecMat(v, pw[j]);
            e >>= 1; j++;
        }
        long long ans = 0;
        for (int s = 0; s < S; s++) ans = (ans + v[s]) % MOD;
        os << ans << "\n";
    }
    return 0;
}
