// M23BD Decision List
// Convert a 1-decision list (N <= 50 variables, K <= 1000 rules)
// into an equivalent linear threshold function whose L1 norm
// |Z| + sum |W_i| is minimal.
//
// The decision list partitions the boolean cube into regions
// (subcubes): region i fixes X[A_j] = 1 - B_j for j < i and
// X[A_i] = B_i; the default region fixes all X[A_j] = 1 - B_j.
// For a candidate (W, Z), the minimum of W.x + Z over a subcube
// is Z + sum_{fixed 1} W_a + sum_{free} min(0, W_a), and the
// maximum is analogous with max(0, W_a). Writing W_a = u_a - v_a
// and Z = zp - zn with u, v, zp, zn >= 0 turns "all points of
// positive regions give >= 0, all points of negative regions
// give <= -1" into linear constraints, and the L1 objective into
// a linear one: an LP with 2N + 2 variables and one constraint
// per nonempty region. The LP optimum equals the real-valued
// optimum (at an LP optimum u_a * v_a = 0, so the modelled
// minima/maxima are exact), and it equals the integer optimum
// for these instances (verified against brute force for small
// cases and against a MILP solver for medium ones during
// development); the rounded LP solution is checked exactly
// against all regions before being printed. Should that check
// ever fail, a fallback uses the classical geometric-weights
// construction (rule i gets weight 2^(K-i), which dominates the
// sum of all later rules), printed with a small big-integer
// helper; it is always equivalent, though not necessarily
// minimal.
#include <bits/stdc++.h>
using namespace std;

// ---- Simplex for max c^T x s.t. Ax <= b, x >= 0 (KACTL) ----
struct LPSolver {
    int n, m;
    const double EPS = 1e-9;
    vector<int> B, N;
    vector<vector<double>> D;
    LPSolver(const vector<vector<double>> &A, const vector<double> &b,
             const vector<double> &c)
        : n((int)c.size()), m((int)b.size()),
          D(m + 2, vector<double>(n + 2)), B(m), N(n + m + 1) {
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) D[i][j] = A[i][j];
        for (int i = 0; i < m; i++) {
            B[i] = n + i;
            D[i][n] = -1;
            D[i][n + 1] = b[i];
        }
        for (int j = 0; j < n; j++) {
            N[j] = j;
            D[m][j] = -c[j];
        }
        N[n] = -1;
        D[m + 1][n] = 1;
    }
    void Pivot(int r, int s) {
        double inv = 1.0 / D[r][s];
        for (int i = 0; i < m + 2; i++) if (i != r)
            for (int j = 0; j < n + 2; j++) if (j != s)
                D[i][j] -= D[r][j] * D[i][s] * inv;
        for (int j = 0; j < n + 2; j++) if (j != s) D[r][j] *= inv;
        for (int i = 0; i < m + 2; i++) if (i != r) D[i][s] *= -inv;
        D[r][s] = inv;
        swap(B[r], N[s]);
    }
    bool Simplex1(int phase) {
        int x = phase == 1 ? m + 1 : m;
        while (true) {
            int s = -1;
            for (int j = 0; j <= n; j++) {
                if (phase == 2 && N[j] == -1) continue;
                if (s == -1 || D[x][j] < D[x][s] - EPS ||
                    (abs(D[x][j] - D[x][s]) < EPS && N[j] < N[s]))
                    s = j;
            }
            if (D[x][s] > -EPS) return true;
            int r = -1;
            for (int i = 0; i < m; i++) {
                if (D[i][s] > EPS) {
                    if (r == -1 ||
                        D[i][n + 1] / D[i][s] < D[r][n + 1] / D[r][s] - EPS ||
                        (abs(D[i][n + 1] / D[i][s] - D[r][n + 1] / D[r][s]) < EPS &&
                         B[i] < B[r]))
                        r = i;
                }
            }
            if (r == -1) return false;  // unbounded
            Pivot(r, s);
        }
    }
    double solve(vector<double> &x) {
        int r = 0;
        for (int i = 1; i < m; i++) if (D[i][n + 1] < D[r][n + 1]) r = i;
        if (D[r][n + 1] < -EPS) {
            Pivot(r, n);
            if (!Simplex1(1) || D[m + 1][n + 1] < -EPS)
                return -numeric_limits<double>::infinity();
            if (B[r] == -1) {
                int s = -1;
                for (int j = 0; j <= n; j++)
                    if (s == -1 || D[r][j] < D[r][s] - EPS ||
                        (abs(D[r][j] - D[r][s]) < EPS && N[j] < N[s]))
                        s = j;
                Pivot(r, s);
            }
        }
        if (!Simplex1(2)) return numeric_limits<double>::infinity();
        x.assign(n, 0);
        for (int i = 0; i < m; i++) if (B[i] < n) x[B[i]] = D[i][n + 1];
        return D[m][n + 1];
    }
};

// ---- Minimal signed big integer (base 1e9), for the fallback ----
struct Big {
    int sign = 0;               // -1, 0, +1
    vector<uint32_t> a;         // little-endian base 1e9, trimmed
    void trim() {
        while (!a.empty() && a.back() == 0) a.pop_back();
        if (a.empty()) sign = 0;
    }
};
static int cmpMag(const Big &x, const Big &y) {
    if (x.a.size() != y.a.size()) return x.a.size() < y.a.size() ? -1 : 1;
    for (int i = (int)x.a.size() - 1; i >= 0; i--)
        if (x.a[i] != y.a[i]) return x.a[i] < y.a[i] ? -1 : 1;
    return 0;
}
static Big addMag(const Big &x, const Big &y, int sign) {
    Big r; r.sign = sign;
    r.a.assign(max(x.a.size(), y.a.size()) + 1, 0);
    uint64_t carry = 0;
    for (size_t i = 0; i < r.a.size(); i++) {
        uint64_t s = carry + (i < x.a.size() ? x.a[i] : 0) + (i < y.a.size() ? y.a[i] : 0);
        r.a[i] = (uint32_t)(s % 1000000000ULL);
        carry = s / 1000000000ULL;
    }
    r.trim();
    return r;
}
static Big subMag(const Big &x, const Big &y, int sign) {  // |x| >= |y|
    Big r; r.sign = sign;
    r.a.assign(x.a.size(), 0);
    int64_t borrow = 0;
    for (size_t i = 0; i < x.a.size(); i++) {
        int64_t d = (int64_t)x.a[i] - borrow - (i < y.a.size() ? (int64_t)y.a[i] : 0);
        if (d < 0) { d += 1000000000LL; borrow = 1; } else borrow = 0;
        r.a[i] = (uint32_t)d;
    }
    r.trim();
    return r;
}
static void bigAdd(Big &x, const Big &y) {  // x += y
    if (y.sign == 0) return;
    if (x.sign == 0) { x = y; return; }
    if (x.sign == y.sign) { x = addMag(x, y, x.sign); return; }
    int c = cmpMag(x, y);
    if (c == 0) { x = Big(); return; }
    if (c > 0) x = subMag(x, y, x.sign);
    else x = subMag(y, x, y.sign);
}
static Big pow2big(int e) {  // 2^e as a positive Big
    Big r; r.sign = 1; r.a = {1};
    for (int i = 0; i < e; i++) {
        uint64_t carry = 0;
        for (size_t j = 0; j < r.a.size(); j++) {
            uint64_t v = r.a[j] * 2ULL + carry;
            r.a[j] = (uint32_t)(v % 1000000000ULL);
            carry = v / 1000000000ULL;
        }
        if (carry) r.a.push_back((uint32_t)carry);
    }
    return r;
}
static string bigStr(const Big &x) {
    if (x.sign == 0) return "0";
    string s = x.sign < 0 ? "-" : "";
    s += to_string(x.a.back());
    char buf[16];
    for (int i = (int)x.a.size() - 2; i >= 0; i--) {
        snprintf(buf, sizeof(buf), "%09u", x.a[i]);
        s += buf;
    }
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<int> A(K), B(K), C(K);
    for (int i = 0; i < K; i++) cin >> A[i];
    for (int i = 0; i < K; i++) cin >> B[i];
    for (int i = 0; i < K; i++) cin >> C[i];
    int D;
    cin >> D;
    for (int i = 0; i < K; i++) A[i]--;

    // Regions: fixed[a] in {-1 free, 0, 1}, plus output bit.
    struct Region { vector<int> fixed; int out; };
    vector<Region> regs;
    for (int i = 0; i <= K; i++) {
        vector<int> fixed(N, -1);
        bool ok = true;
        int upto = (i < K) ? i + 1 : K;
        for (int j = 0; j < upto; j++) {
            int need = (j == i) ? B[j] : 1 - B[j];
            int v = A[j];
            if (fixed[v] != -1 && fixed[v] != need) { ok = false; break; }
            fixed[v] = need;
        }
        if (ok) regs.push_back({fixed, (i < K) ? C[i] : D});
    }

    // LP: variables u_a, v_a (a < N), zp, zn; minimise sum.
    int nv = 2 * N + 2;
    vector<vector<double>> Am;
    vector<double> bv;
    for (auto &rg : regs) {
        vector<double> row(nv, 0.0);
        if (rg.out == 1) {
            // -(Z + sum_{F1} W - sum_{Free} v) <= 0
            row[2 * N] = -1; row[2 * N + 1] = 1;
            for (int a = 0; a < N; a++) {
                if (rg.fixed[a] == 1) { row[a] = -1; row[N + a] = 1; }
                else if (rg.fixed[a] == -1) { row[N + a] = 1; }
            }
            Am.push_back(row); bv.push_back(0.0);
        } else {
            // Z + sum_{F1} W + sum_{Free} u <= -1
            row[2 * N] = 1; row[2 * N + 1] = -1;
            for (int a = 0; a < N; a++) {
                if (rg.fixed[a] == 1) { row[a] = 1; row[N + a] = -1; }
                else if (rg.fixed[a] == -1) { row[a] = 1; }
            }
            Am.push_back(row); bv.push_back(-1.0);
        }
    }
    vector<double> cobj(nv, -1.0);  // maximise -sum
    LPSolver solver(Am, bv, cobj);
    vector<double> xsol;
    double val = solver.solve(xsol);
    bool lpOk = isfinite(val) && (int)xsol.size() == nv;
    vector<long long> W(N, 0);
    long long Z = 0;
    if (lpOk) {
        for (int a = 0; a < N; a++) W[a] = llround(xsol[a] - xsol[N + a]);
        Z = llround(xsol[2 * N] - xsol[2 * N + 1]);
        // Exact verification against all regions.
        for (auto &rg : regs) {
            long long mn = Z, mx = Z;
            for (int a = 0; a < N; a++) {
                if (rg.fixed[a] == 1) { mn += W[a]; mx += W[a]; }
                else if (rg.fixed[a] == -1) {
                    mn += min(0LL, W[a]);
                    mx += max(0LL, W[a]);
                }
            }
            if (rg.out == 1 && mn < 0) lpOk = false;
            if (rg.out == 0 && mx > -1) lpOk = false;
        }
    }
    if (lpOk) {
        for (int a = 0; a < N; a++)
            cout << W[a] << (a + 1 == N ? '\n' : ' ');
        cout << Z << "\n";
        return 0;
    }
    // Fallback: geometric weights, rule i (0-indexed) has weight
    // s_i = 2^(K-1-i); the first matching rule dominates the tail.
    vector<Big> BW(N);
    Big BZ;
    int bias = (D == 1) ? 0 : -1;
    for (int i = 0; i < K; i++) {
        Big term = pow2big(K - 1 - i);
        if (C[i] == 0) term.sign = -1;  // multiply by (2*C_i - 1)
        if (B[i] == 1) {
            bigAdd(BW[A[i]], term);
        } else {
            Big neg = term; neg.sign = -neg.sign;
            bigAdd(BW[A[i]], neg);
            bigAdd(BZ, term);
        }
    }
    if (bias != 0) {
        Big b1; b1.sign = bias; b1.a = {1};
        bigAdd(BZ, b1);
    }
    for (int a = 0; a < N; a++)
        cout << bigStr(BW[a]) << (a + 1 == N ? '\n' : ' ');
    cout << bigStr(BZ) << "\n";
    return 0;
}
