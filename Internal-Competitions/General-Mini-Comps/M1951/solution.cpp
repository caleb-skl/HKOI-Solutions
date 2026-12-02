// M1951 Spiral Sum
// The spiral fills layer by layer; within one layer the value is
//   base(k) + offset,  base(k) = N^2 - m^2,  m = N - 2k.
// Split the grid into four cones by which margin (top/left/bottom/right)
// attains the layer index k.  Inside a cone the value is a quadratic
// polynomial in the row/column, so a rectangle sum decomposes into O(1)
// polynomial range sums.  All arithmetic uses __int128 (the answer can
// reach ~N^4/2 = 5*10^35 < 2^127, and every intermediate stays below
// ~10^37 in absolute value).
// (the answer can reach ~N^4 = 10^36).
#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;
using Poly = vector<i128>; // ascending coefficients

static Poly padd(const Poly& a, const Poly& b) {
    Poly r(max(a.size(), b.size()), i128(0));
    for (size_t i = 0; i < a.size(); i++) r[i] += a[i];
    for (size_t i = 0; i < b.size(); i++) r[i] += b[i];
    return r;
}
static Poly pmul(const Poly& a, const Poly& b) {
    if (a.empty() || b.empty()) return {};
    Poly r(a.size() + b.size() - 1, i128(0));
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < b.size(); j++) r[i + j] += a[i] * b[j];
    return r;
}
// S_p(n) = 1^p + ... + n^p for n >= 0 (0 for n <= 0), p = 0..3
static i128 powerSum(int p, long long n) {
    if (n <= 0) return i128(0);
    i128 N = n;
    if (p == 0) return N;
    if (p == 1) return N * (N + 1) / 2;
    if (p == 2) return N * (N + 1) * (2 * N + 1) / 6;
    i128 t = N * (N + 1) / 2;
    return t * t; // p == 3
}
static i128 sumPoly(const Poly& P, long long a, long long b) {
    if (a > b) return i128(0);
    i128 s = 0;
    for (size_t j = 0; j < P.size(); j++)
        if (P[j] != 0) s += P[j] * (powerSum((int)j, b) - powerSum((int)j, a - 1));
    return s;
}

// A linear form alpha*x + beta.
struct Lin { long long alpha, beta; };
static long long evalLin(Lin f, long long x) { return f.alpha * x + f.beta; }
static Poly linPoly(Lin f) { return Poly{i128(f.beta), i128(f.alpha)}; }

// Sum over x in [x1, x2] of sum_{y=lo(x)}^{hi(x)} (P(x) + s*y), where
// lo = max(loConst, loForm), hi = min(hiConst, hiForm); empty ranges skipped.
static i128 slab(long long x1, long long x2, long long loConst, Lin loForm,
                    long long hiConst, Lin hiForm, const Poly& P, long long s) {
    if (x1 > x2) return i128(0);
    // Candidate breakpoints: every crossing of two of the four lines.
    Lin lines[4] = {{0, loConst}, loForm, {0, hiConst}, hiForm};
    vector<long long> pts = {x1, x2 + 1};
    for (int i = 0; i < 4; i++)
        for (int j = i + 1; j < 4; j++) {
            long long da = lines[i].alpha - lines[j].alpha;
            if (da == 0) continue;
            long double root = (long double)(lines[j].beta - lines[i].beta) / (long double)da;
            for (long long d = -2; d <= 2; d++) {
                long long cand = (long long)floor(root) + d;
                if (cand > x1 && cand < x2 + 1) pts.push_back(cand);
            }
        }
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    i128 total = 0;
    for (size_t i = 0; i + 1 < pts.size(); i++) {
        long long a = pts[i], b = pts[i + 1] - 1;
        if (a > b) continue;
        // Branch selection is constant on [a, b]; read it off at a.
        Lin loF = evalLin(loForm, a) >= loConst ? loForm : Lin{0, loConst};
        Lin hiF = evalLin(hiForm, a) <= hiConst ? hiForm : Lin{0, hiConst};
        if (evalLin(loF, a) > evalLin(hiF, a)) continue; // empty throughout
        Poly loP = linPoly(loF), hiP = linPoly(hiF);
        Poly cnt = padd(hiP, Poly{i128(1)}); // hi - lo + 1
        for (size_t k = 0; k < loP.size() && k < cnt.size(); k++) cnt[k] -= loP[k];
        Poly sumY = pmul(padd(loP, hiP), cnt);  // (lo+hi)*cnt, always even per x
        total += sumPoly(pmul(cnt, P), a, b);
        total += i128(s) * (sumPoly(sumY, a, b) / 2);
    }
    return total;
}

static i128 rectSum(long long N, long long r1, long long c1, long long r2, long long c2) {
    i128 NN = N;
    i128 total = 0;
    // base polynomial for m = alpha*x + beta: N^2 - (alpha*x + beta)^2
    auto basePoly = [&](long long alpha, long long beta) {
        i128 A = alpha, B = beta;
        return Poly{NN * NN - B * B, -2 * A * B, -A * A};
    };
    // LEFT cone: x = c, value = base + r - c + 1, m = -2c + (N + 2)
    {
        Poly P = basePoly(-2, N + 2);
        P[0] += 1; P[1] += -1; // - c + 1
        total += slab(c1, min(c2, (N + 1) / 2), r1, {1, 0}, r2, {-1, N + 1}, P, +1);
    }
    // RIGHT cone: x = c, value = base + 2m + c - 1 - r, m = 2c - N
    {
        Poly P = basePoly(2, -N);
        // + 2(2c - N) + c - 1
        P[0] += -2 * NN - 1; P[1] += 5;
        total += slab(max(c1, (N + 3) / 2), c2, r1, {-1, N + 1}, r2, {1, -1}, P, -1);
    }
    // BOTTOM cone: x = r, value = base + m + c - (N - r) - 1, m = 2r - N
    {
        Poly P = basePoly(2, -N);
        // + (2r - N) - (N - r) - 1 = 3r - 2N - 1
        P[0] += -2 * NN - 1; P[1] += 3;
        total += slab(max(r1, (N + 2) / 2), r2, c1, {-1, N + 2}, c2, {1, 0}, P, +1);
    }
    // TOP cone: x = r, value = base + 3m - 1 + N - r - c, m = -2r + (N + 2)
    {
        Poly P = basePoly(-2, N + 2);
        // + 3(-2r + N + 2) - 1 + N - r = -7r + 4N + 5
        P[0] += 4 * NN + 5; P[1] += -7;
        total += slab(r1, min(r2, N / 2), c1, {1, 1}, c2, {-1, N}, P, -1);
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("spiral.in", "r", stdin)) return 0;
    if (!freopen("spiral.out", "w", stdout)) return 0;
    long long N, r1, c1, r2, c2;
    if (!(cin >> N >> r1 >> c1 >> r2 >> c2)) return 0;
    i128 total = rectSum(N, r1, c1, r2, c2);
    string out;
    i128 tmp = total;
    if (tmp == 0) out = "0";
    while (tmp > 0) { out.push_back(char('0' + int(tmp % 10))); tmp /= 10; }
    reverse(out.begin(), out.end());
    cout << out << "\n";
    return 0;
}
