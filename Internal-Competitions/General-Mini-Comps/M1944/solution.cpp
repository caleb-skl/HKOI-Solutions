// M1944 Prime Scrabble (output-only task)
//
// Usage: solution <input-file> <output-file> [time-budget-seconds] [seed]
//
// The input file has 11 lines: A0..A9 (tile counts per digit) and s_target.
// The output file gets p on the first line, then p primes, one per line.
// Score for a case is s = 2t + p (t = tiles left over); full marks iff
// s <= s_target. In all ten official cases the target equals the
// use-everything optimum (use every tile, with the minimum feasible number
// of primes of at most 9 digits), so the solver plans for exactly that:
// a length plan (multiset of prime lengths summing to the tile total, count
// = s_target, possibly including 1-digit primes when ending digits
// {1,3,7,9} are too scarce), then a randomised constructive search:
// for each planned length, pick a first digit (!= 0), a last digit
// (in {1,3,7,9}), and middle digits from the remaining pool, guarded so
// the leftover pool can still fill the remaining slots (enough ending
// digits, enough non-zero digits, zeros fit in the remaining middles,
// digit sum of every prime > 3 not divisible by 3), then shuffle the
// middle and test with deterministic Miller-Rabin (bases {2,7,61},
// exact below 2^32). Failed primes are resampled; failed constructions
// restart; failed plans fall through to the next candidate plan.

#include <bits/stdc++.h>
using namespace std;

using u64 = uint64_t;
using u32 = uint32_t;

static u64 mod_pow(u64 a, u64 e, u64 m) {
    __uint128_t r = 1, b = a % m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return (u64)r;
}

// Deterministic Miller-Rabin for 32-bit integers (bases {2, 7, 61}).
static bool isPrime(u32 n) {
    if (n < 2) return false;
    for (u32 p : {2u, 3u, 5u, 7u, 11u, 13u, 17u, 19u, 23u, 29u, 31u, 37u}) {
        if (n % p == 0) return n == p;
    }
    u32 d = n - 1;
    int s = 0;
    while ((d & 1u) == 0) { d >>= 1; ++s; }
    for (u32 a : {2u, 7u, 61u}) {
        if (a % n == 0) continue;
        u64 x = mod_pow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = x * x % n;
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

static bool isEndingDigit(int d) { return d == 1 || d == 3 || d == 7 || d == 9; }

static int totalTiles(const array<int, 10>& c) {
    int t = 0;
    for (int x : c) t += x;
    return t;
}
static int endingCount(const array<int, 10>& c) {
    return c[1] + c[3] + c[7] + c[9];
}
static int digitSum(const array<int, 10>& c) {
    int s = 0;
    for (int d = 0; d < 10; ++d) s += d * c[d];
    return s;
}

// Can the leftover pool still fill the remaining prime lengths (all >= 2)?
static bool feasible(const array<int, 10>& pool, const vector<int>& remLens) {
    if (remLens.empty()) return totalTiles(pool) == 0;
    int rem = (int)remLens.size();
    int middles = 0;
    for (int L : remLens) middles += L - 2;
    if (pool[0] > middles) return false;                       // zeros only fit in middles
    if (endingCount(pool) < rem) return false;                 // one ending digit per prime
    int nonzero = totalTiles(pool) - pool[0];
    if (nonzero < 2 * rem) return false;                       // firsts + endings are distinct non-zero slots
    if (rem == 1 && remLens[0] >= 2 && digitSum(pool) % 3 == 0) return false; // last prime would be divisible by 3
    return true;
}

struct Plan {
    vector<int> singles; // digits used as 1-digit primes
    vector<int> lens;    // lengths of multi-digit primes, longest first
};

static vector<Plan> makePlans(const array<int, 10>& A, int target) {
    int T = totalTiles(A);
    vector<Plan> plans;
    int pMin = (T + 8) / 9;
    for (int ptot = target; ptot >= pMin; --ptot) {
        for (int o = 0; o <= ptot; ++o) { // o = number of 1-digit primes
            int remPrimes = ptot - o;
            int remTiles = T - o;
            if (remPrimes == 0) {
                if (remTiles != 0) continue;
            } else {
                if (remTiles < 2 * remPrimes || remTiles > 9 * remPrimes) continue;
            }
            // singles: prefer 2 and 5 (not ending digits), then 3 and 7
            int need25 = min(o, A[2] + A[5]);
            int need37 = o - need25;
            if (need37 > A[3] + A[7]) continue;
            // endings left for the multi-digit primes
            if (endingCount(A) - need37 < remPrimes) continue;
            // zeros must fit into middles (singles are never 0)
            int middles = remTiles - 2 * remPrimes;
            if (A[0] > middles) continue;
            Plan pl;
            for (int d : {2, 5, 3, 7}) {
                int take = min(o - (int)pl.singles.size(), A[d]);
                for (int i = 0; i < take; ++i) pl.singles.push_back(d);
            }
            if ((int)pl.singles.size() != o) continue;
            if (remPrimes > 0) {
                int base = remTiles / remPrimes, extra = remTiles % remPrimes;
                for (int i = 0; i < extra; ++i) pl.lens.push_back(base + 1);
                for (int i = extra; i < remPrimes; ++i) pl.lens.push_back(base);
                sort(pl.lens.begin(), pl.lens.end(), greater<int>());
            }
            plans.push_back(pl);
        }
    }
    return plans;
}

struct Solver {
    array<int, 10> A;
    mt19937_64 rng;
    chrono::time_point<chrono::steady_clock, chrono::duration<double>> deadline;

    bool expired() const { return chrono::steady_clock::now() > deadline; }

    int pickWeighted(const array<int, 10>& cnt, const function<double(int)>& w) {
        double tot = 0;
        double ws[10];
        for (int d = 0; d < 10; ++d) {
            ws[d] = cnt[d] > 0 ? w(d) * cnt[d] : 0.0;
            tot += ws[d];
        }
        if (tot <= 0) return -1;
        uniform_real_distribution<double> U(0, tot);
        double x = U(rng);
        for (int d = 0; d < 10; ++d) {
            x -= ws[d];
            if (x <= 0) return d;
        }
        return 9;
    }

    // Try to build one prime of length L from pool (pool is modified only on success).
    bool buildPrime(array<int, 10>& pool, int L, const vector<int>& remAfter, u32& out) {
        for (int attempt = 0; attempt < 400 && !expired(); ++attempt) {
            array<int, 10> tmp = pool;
            vector<int> mid;
            // last digit
            int last = pickWeighted(tmp, [](int d) { return isEndingDigit(d) ? 1.0 : 0.0; });
            if (last < 0) return false;
            tmp[last]--;
            // first digit: non-zero, avoid ending digits when they are scarce
            int endingsLeft = endingCount(tmp);
            int needEndAfter = (int)remAfter.size();
            bool tight = endingsLeft <= needEndAfter + 1;
            int first = pickWeighted(tmp, [&](int d) {
                if (d == 0) return 0.0;
                if (tight && isEndingDigit(d)) return 0.15;
                return 1.0;
            });
            if (first < 0) continue;
            tmp[first]--;
            // middle digits: boost zeros (hardest to place) and plentiful digits
            bool ok = true;
            for (int i = 0; i < L - 2; ++i) {
                int d = pickWeighted(tmp, [](int dd) { return dd == 0 ? 3.0 : 1.0; });
                if (d < 0) { ok = false; break; }
                tmp[d]--;
                mid.push_back(d);
            }
            if (!ok) continue;
            int sum = first + last;
            for (int d : mid) sum += d;
            if (sum % 3 == 0) continue; // divisible by 3
            if (!feasible(tmp, remAfter)) continue;
            // shuffle middles and test
            for (int sh = 0; sh < 400; ++sh) {
                shuffle(mid.begin(), mid.end(), rng);
                u64 val = (u64)first;
                for (int d : mid) val = val * 10 + (u64)d;
                val = val * 10 + (u64)last;
                if (val <= 999999937ull && isPrime((u32)val)) {
                    pool = tmp;
                    out = (u32)val;
                    return true;
                }
            }
        }
        return false;
    }

    bool tryPlan(const Plan& pl, vector<u32>& result) {
        array<int, 10> pool = A;
        result.clear();
        for (int d : pl.singles) {
            if (pool[d] <= 0) return false;
            pool[d]--;
            result.push_back((u32)d);
        }
        for (size_t i = 0; i < pl.lens.size(); ++i) {
            vector<int> remAfter(pl.lens.begin() + i + 1, pl.lens.end());
            u32 val;
            if (!buildPrime(pool, pl.lens[i], remAfter, val)) return false;
            result.push_back(val);
        }
        return totalTiles(pool) == 0;
    }

    bool solve(int target, vector<u32>& result) {
        auto plans = makePlans(A, target);
        for (const Plan& pl : plans) {
            for (int restart = 0; restart < 300 && !expired(); ++restart) {
                if (tryPlan(pl, result)) return true;
            }
            if (expired()) break;
        }
        return false;
    }
};

int main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: solution <input-file> <output-file> [seconds] [seed]\n");
        return 2;
    }
    ifstream in(argv[1]);
    if (!in) { fprintf(stderr, "cannot open input\n"); return 2; }
    Solver solver;
    for (int d = 0; d < 10; ++d) in >> solver.A[d];
    int target;
    in >> target;
    double budget = argc >= 4 ? atof(argv[3]) : 60.0;
    u64 seed = argc >= 5 ? strtoull(argv[4], nullptr, 10)
                         : (u64)chrono::steady_clock::now().time_since_epoch().count();
    solver.rng.seed(seed);
    solver.deadline = chrono::steady_clock::now() + chrono::duration<double>(budget);

    vector<u32> result;
    if (!solver.solve(target, result)) {
        fprintf(stderr, "no solution found within budget\n");
        return 1;
    }
    ofstream out(argv[2]);
    out << result.size() << "\n";
    for (u32 v : result) out << v << "\n";
    return 0;
}
