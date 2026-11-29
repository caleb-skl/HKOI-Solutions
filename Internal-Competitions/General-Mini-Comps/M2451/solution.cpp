// M2451 Fractional Programming
//
// Return a list of pairs (A_i, B_i) with 1 <= A_i, B_i <= 1e18,
// gcd(A_i, B_i) = 1, B_i not dividing A_i, chained by A_{i+1} = B_i.
// Writing F_i = A_i / B_i, the procedure repeatedly replaces the
// current value x by x * F_i for the first i with x * F_i an integer
// (equivalently B_i | x, since gcd(A_i, B_i) = 1) and stops when no
// pair applies. Starting from N it must stop at exactly M, using at
// most K replacements. We return exactly K pairs; any pairs beyond
// the working ones are inert (they never apply), as the researched
// statement fixes the number of pairs at K.
//
// If N | M and N < M there is no answer: the first pair that ever
// applies has B_i | N, hence B_i | M, so it would still apply at M
// and the procedure could never stop there. (Sample 2: 6 -> 18.)
// If N = M a single inert pair (1, p), p a large prime not dividing
// N, already works: nothing applies and the procedure stops at once.
//
// Otherwise write g = gcd(N, M), N = g n', M = g m'. If the pairs are
// applied in reverse list order along a chain v_0, ..., v_L with
// F_i = v_{i-1} / v_i, the visited values are s * v_j and the total
// effect telescopes to N -> M whenever s v_L = N and s v_0 = M.
// Taking s = g gives the single pair (m', n'); it stops at M iff
// n' does not divide M, i.e. iff n' does not divide g. When n' | g
// (so K = 1 is impossible: the only candidate pair is (m', n')),
// take s = 1 with one large prime p in between: (M, p), (p, N).
// The second pair applies first (p does not divide N), then the
// first; at M neither applies, since p does not divide M and
// N does not divide M.
//
// Padding pairs (prev, B) use B = 2^59 or 3^37 (alternating), or a
// fresh large prime when prev is divisible by 6: each such B is
// coprime to prev, does not divide prev, and never divides a visited
// value, so the padded pairs never apply.
#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using u128 = __uint128_t;

static u64 mod_mul(u64 a, u64 b, u64 mod) { return (u128)a * b % mod; }

static u64 mod_pow(u64 a, u64 d, u64 mod) {
    u64 r = 1;
    while (d) {
        if (d & 1) r = mod_mul(r, a, mod);
        a = mod_mul(a, a, mod);
        d >>= 1;
    }
    return r;
}

// Deterministic Miller-Rabin for 64-bit integers.
static bool is_prime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL,
                  23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (u64 a : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL,
                  23ULL, 29ULL, 31ULL, 37ULL}) {
        u64 x = mod_pow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mod_mul(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

// Distinct primes just below 1e18, handed out in decreasing order.
struct PrimeGen {
    i64 cur = 999999999999999999LL; // 1e18 - 1
    i64 next() {
        while (!is_prime((u64)cur)) cur -= 2;
        i64 r = cur;
        cur -= 2;
        return r;
    }
};

optional<vector<pair<i64, i64>>> fractional(int N_, int M_, int K_) {
    i64 N = N_, M = M_, K = K_;
    if (K < 1) return nullopt;
    vector<pair<i64, i64>> ans;
    vector<i64> visited; // every value the procedure visits
    PrimeGen gen;
    if (N == M) {
        i64 P = gen.next();
        ans.push_back({1, P});
        visited = {N};
    } else if (M % N == 0) {
        return nullopt; // N | M with N < M
    } else {
        i64 g = std::gcd(N, M);
        i64 np = N / g, mp = M / g; // n', m'
        if (g % np != 0) {
            ans.push_back({mp, np});
            visited = {N, M};
        } else {
            if (K < 2) return nullopt;
            i64 p = gen.next();
            ans.push_back({M, p});
            ans.push_back({p, N});
            visited = {N, p, M};
        }
    }
    const i64 P2 = (i64)1 << 59; // 2^59
    i64 P3 = 1;
    for (int i = 0; i < 37; i++) P3 *= 3; // 3^37
    while ((i64)ans.size() < K) {
        i64 prev = ans.back().second;
        i64 chosen = -1;
        for (i64 cand : {P2, P3}) {
            if (std::gcd(prev, cand) != 1) continue;
            if (prev % cand == 0) continue; // need cand not | prev
            bool inert = true;
            for (i64 v : visited) {
                if (v % cand == 0) { inert = false; break; }
            }
            if (inert) { chosen = cand; break; }
        }
        if (chosen == -1) chosen = gen.next(); // fresh large prime
        ans.push_back({prev, chosen});
    }
    return ans;
}

#ifdef LOCAL_TEST
// Sample grader: read T, then T lines "N M K"; for each, print the
// size of the answer followed by the pairs, or "Impossible".
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N, M, K;
        cin >> N >> M >> K;
        auto res = fractional(N, M, K);
        if (!res) {
            cout << "Impossible\n";
            continue;
        }
        cout << res->size() << "\n";
        for (auto &pr : *res) cout << pr.first << ' ' << pr.second << "\n";
    }
    return 0;
}
#endif
