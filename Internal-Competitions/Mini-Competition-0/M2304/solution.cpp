// M2304 Tricks and Traps
// With x cake-operations and y people-operations (x + y = M)
// the final people are D = N - yQ >= 1 and the final cakes
// are A = C + xP; we need D | A and A >= D.  Eliminating y:
// Q*A - P*D = Q(C + MP) - PN =: K is constant.  If K != 0
// then D | A forces D | K, so D is a divisor of K with
// D = N (mod Q) and y = (N - D)/Q in [0, M]; each candidate
// is checked directly.  If K == 0 then A/D = P/Q for all y,
// so divisibility with quotient >= 1 holds iff Q | P, and
// y = 0 works.  |K| <= ~1.02e14, factored by trial
// division up to 1e7.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, C, M, P, Q;
    if (!(cin >> N >> C >> M >> P >> Q)) return 0;
    auto feasible = [&](long long y) -> bool {
        if (y < 0 || y > M) return false;
        i128 D = (i128)N - (i128)y * Q;
        if (D < 1) return false;
        i128 A = (i128)C + (i128)(M - y) * P;
        return A >= D && A % D == 0;
    };
    long long answerY = -1;
    i128 K = (i128)Q * ((i128)C + (i128)M * P) - (i128)P * N;
    if (K == 0) {
        // A/D = P/Q exactly for every y, so D | A with quotient
        // >= 1 holds iff Q divides P; then y = 0 already works.
        if (P % Q == 0 && feasible(0)) answerY = 0;
    } else {
        long long kabs = (long long)(K > 0 ? K : -K);
        long long tmp = kabs;
        vector<pair<long long, int>> fac;
        for (long long p = 2; p * p <= tmp; p += (p == 2 ? 1 : 2)) {
            if (tmp % p == 0) {
                int cnt = 0;
                while (tmp % p == 0) { tmp /= p; cnt++; }
                fac.push_back({p, cnt});
            }
        }
        if (tmp > 1) fac.push_back({tmp, 1});
        vector<long long> divisors = {1};
        for (auto [p, cnt] : fac) {
            size_t sz = divisors.size();
            long long mul = 1;
            for (int e = 1; e <= cnt; e++) {
                mul *= p;
                for (size_t i = 0; i < sz; i++) divisors.push_back(divisors[i] * mul);
            }
        }
        for (long long D : divisors) {
            if (D > N) continue;
            if ( (N - D) % Q != 0 ) continue;
            long long y = (N - D) / Q;
            if (feasible(y)) { answerY = y; break; }
        }
    }
    if (answerY < 0) {
        cout << "Impossible\n";
    } else {
        cout << "Possible\n" << (M - answerY) << ' ' << answerY << "\n";
    }
    return 0;
}
