#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

// PL25F Faster Route.
// f(u) = Alice's arrival = u + alpha(u) + 1 + C, where alpha(u)
// is her wait at the PCMS light (period 2A: wait A - r if
// u mod 2A = r < A, else 0). g(v) = Bob's arrival =
// v + beta(v) + 1 + C with beta(v) Bob's wait at the LSC light
// on reaching it at v + C. The 1 + C cancel in comparisons:
// case 1 (u > v, f(u) < g(v)) needs beta(v) - alpha(u) > u - v;
// case 2 symmetric. For fixed v, pA(u) = u + alpha(u) is
// non-decreasing, so the valid u form a prefix interval:
// term1(v) = max(0, min(U, RA(v + beta(v))) - v) with
// RA(T) = (T - 1) - penA(T - 1), penA(t) = (t mod 2A) + 1 if
// t mod 2A < A else 0. Away from the U boundary this is
// max(0, b - 1 - penA(v + b - 1)), periodic in v with the pen
// arguments running over a single residue coset modulo 2A
// (constant modulo 2 gcd(A, B)); full cycles are summed from a
// pen histogram, and the at most two distinct rotations and
// two distinct tail lengths get their own histogram tables.
// Case 2 is symmetric with penB and offset A + C - 1.
// Total O(A + B) per test case.

static inline int64 penA(int64 t, int64 A) {
    int64 r = t % (2 * A);
    return r < A ? r + 1 : 0;
}
static inline int64 penB(int64 t, int64 B) {
    int64 r = t % (2 * B);
    return r < B ? r + 1 : 0;
}
static inline int64 alphaW(int64 u, int64 A) {
    int64 r = u % (2 * A);
    return r < A ? A - r : 0;
}
static inline int64 betaW(int64 v, int64 B, int64 C) {
    int64 s = (v + C) % (2 * B);
    return s < B ? B - s : 0;
}
// prefix sums of counts: given pen values (each in [0, P]),
// returns table S where S[w] = sum over pens p of
// max(0, w - 1 - p), for w = 0..W.
static vector<int64> tableFromPens(const vector<int>& pens, int64 P, int64 W) {
    vector<int64> cntLE(P + 1, 0);
    vector<int64> hist(P + 1, 0);
    for (int p : pens) hist[p]++;
    int64 run = 0;
    for (int64 t = 0; t <= P; t++) { run += hist[t]; cntLE[t] = run; }
    vector<int64> S(W + 1, 0);
    int64 acc = 0;
    for (int64 w = 1; w <= W; w++) {
        if (w >= 2) acc += cntLE[min<int64>(w - 2, P)];
        S[w] = acc;
    }
    return S;
}

static int64 solveOne(int64 A, int64 B, int64 C, int64 U, int64 V) {
    int64 total = 0;
    int64 g = std::gcd(A, B);
    // ---------- case 1: u > v, f(u) < g(v) ----------
    {
        int64 bulkMax = min(V, U - B);
        // boundary v in (U - B, min(U, V)]
        int64 lo = max<int64>(0, U - B + 1), hi = min(U, V);
        for (int64 v = lo; v <= hi; v++) {
            int64 b = betaW(v, B, C);
            if (b == 0) continue;
            int64 T = v + b;
            int64 RA = (T == 0) ? -1 : (T - 1) - penA(T - 1, A);
            int64 term = min(U, RA) - v;
            if (term > 0) total += term;
        }
        if (bulkMax >= 0) {
            int64 PA = A / g;
            int64 x0 = ((B - C - 1) % (2 * A) + 2 * A) % (2 * A);
            vector<int> cycPen(PA);
            int64 x = x0;
            for (int64 j = 0; j < PA; j++) {
                cycPen[j] = (int)penA(x, A);
                x += 2 * B;
                if (x >= 2 * A) x %= (2 * A);
            }
            vector<int64> Sfull = tableFromPens(cycPen, A, B);
            int64 qq = C / (2 * B);
            // first pass over red residues: collect requests
            struct Req { int64 b, full, len, idx; };
            vector<Req> reqs;
            set<pair<int64,int64>> needTables;
            for (int64 s = 0; s < B; s++) {
                int64 sigma = ((s - C) % (2 * B) + 2 * B) % (2 * B);
                if (sigma > bulkMax) continue;
                int64 b = B - s;
                int64 L = (bulkMax - sigma) / (2 * B) + 1;
                int64 e = (sigma + C) / (2 * B);
                int64 idx = e % PA;
                int64 full = L / PA, len = L % PA;
                reqs.push_back({b, full, len, idx});
                if (len > 0) needTables.insert({idx, len});
            }
            map<pair<int64,int64>, vector<int64>> tables;
            for (auto &pr : needTables) {
                int64 idx = pr.first, len = pr.second;
                vector<int> window;
                window.reserve(len);
                for (int64 j = 0; j < len; j++)
                    window.push_back(cycPen[(idx + j) % PA]);
                tables[pr] = tableFromPens(window, A, B);
            }
            for (auto &rq : reqs) {
                total += (int64)((i128)rq.full * Sfull[rq.b]);
                if (rq.len > 0) total += tables[{rq.idx, rq.len}][rq.b];
            }
        }
    }
    // ---------- case 2: v > u, g(v) < f(u) ----------
    {
        int64 bulkMax = min(U, V - A);
        int64 lo = max<int64>(0, V - A + 1), hi = min(U, V);
        for (int64 u = lo; u <= hi; u++) {
            int64 a = alphaW(u, A);
            if (a == 0) continue;
            int64 T = u + a + C - 1;
            int64 RB = T - penB(T, B);
            int64 term = min(V, RB - C) - u;
            if (term > 0) total += term;
        }
        if (bulkMax >= 0) {
            int64 PB = B / g;
            int64 t0 = (A + C - 1) % (2 * B);
            vector<int> cycPen(PB);
            int64 t = t0;
            for (int64 j = 0; j < PB; j++) {
                cycPen[j] = (int)penB(t, B);
                t += 2 * A;
                if (t >= 2 * B) t %= (2 * B);
            }
            vector<int64> Sfull = tableFromPens(cycPen, B, A);
            struct Req { int64 a, full, len; };
            vector<Req> reqs;
            set<int64> needLens;
            for (int64 rho = 0; rho < A; rho++) {
                if (rho > bulkMax) break;
                int64 a = A - rho;
                int64 L = (bulkMax - rho) / (2 * A) + 1;
                int64 full = L / PB, len = L % PB;
                reqs.push_back({a, full, len});
                if (len > 0) needLens.insert(len);
            }
            map<int64, vector<int64>> tables;
            for (int64 len : needLens) {
                vector<int> window(cycPen.begin(), cycPen.begin() + len);
                tables[len] = tableFromPens(window, B, A);
            }
            for (auto &rq : reqs) {
                total += (int64)((i128)rq.full * Sfull[rq.a]);
                if (rq.len > 0) total += tables[rq.len][rq.a];
            }
        }
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int64 A, B, C, U, V;
        cin >> A >> B >> C >> U >> V;
        cout << solveOne(A, B, C, U, V) << '\n';
    }
    return 0;
}
