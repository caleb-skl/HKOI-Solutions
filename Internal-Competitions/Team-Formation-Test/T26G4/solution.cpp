// T26G4 Mountains
// Grid N x N (cells (x,y), 1<=x,y<=N). h(cell) = max_i max(0, H_i - |x-X_i| - |y-Y_i|).
// Output any t minimising sum_cells |h(cell) - t| (a median of the heights).
//
// Method: C(v) = #{cells : h >= v} is computed exactly; then binary-search the
// smallest v with C(v) <= floor(N^2/2) and answer t = v-1.
//
// C(v): cells with h >= v are the grid cells covered by L1 balls of radius
// r_i = H_i - v around peaks with H_i >= v. Rotate coordinates:
// u = x + y, w = x - y. An L1 ball becomes an axis-aligned square
// [u_i-r, u_i+r] x [w_i-r, w_i+r], and grid cells are exactly the integer
// points (u,w) with u%2 == w%2 inside the window wlo(u) <= w <= whi(u), where
// wlo(u) = 2-u (u<=N+1) resp. u-2N (u>=N+1), whi(u) = u-2 resp. 2N-u.
//
// Sweep u over all event points (square u-ends, and every u where a window
// line crosses a critical value of some square — A or B+1 (and B+2 in
// phase 2) for the lower line, A-1 or B for the upper line — so that within
// one slab the
// "straddle" classification of every interval w.r.t. both window lines is
// constant). A segment tree over compressed w keeps the covered set with, per
// node, covered length S1 and parity balance D = #even - #odd; the number of
// covered points of row u inside a fixed interval set is (S1 +/- D)/2.
// Per slab: answer = full - below - above, where "full" ignores the window,
// and below/above subtract the points outside the window: intervals lying
// fully outside contribute through (S1,D) range queries, and the at most one
// interval straddling each window line contributes through floor sums over
// the slab's rows (its clipped part grows/shrinks linearly with u).

#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;
const int64 INF64 = (int64)4e18;

// ---------- integer helpers ----------
int64 floorDiv2(int64 x) { return x >= 0 ? x / 2 : -((-x + 1) / 2); }
int64 ceilDiv2(int64 x) { return -floorDiv2(-x); }
// #{ w in [p,q] : w % 2 == r } with mathematical mod, r in {0,1}
int64 countParity(int64 p, int64 q, int r) {
    if (p > q) return 0;
    int64 c = floorDiv2(q - r) - ceilDiv2(p - r) + 1;
    return max<int64>(c, 0);
}
// (#even) - (#odd) over [p,q]
int64 parityBalance(int64 p, int64 q) { return countParity(p, q, 0) - countParity(p, q, 1); }

// sum_{0<=i<n} floor((a*i + b) / m), a,b >= 0, m >= 1  (AtCoder floor_sum)
i128 floor_sum(int64 n, i128 m, i128 a, i128 b) {
    i128 ans = 0;
    while (true) {
        if (a >= m) { ans += (i128)(n - 1) * n / 2 * (a / m); a %= m; }
        if (b >= m) { ans += (i128)n * (b / m); b %= m; }
        i128 y = a * n + b;
        if (y < m) break;
        n = (int64)(y / m);
        b = y % m;
        swap(a, m);
    }
    return ans;
}
i128 floorDiv2i(i128 x) { return x >= 0 ? x / 2 : -((-x + 1) / 2); }
// sum_{u=ua}^{ub-1} floor((a*u + b) / 2), a,b arbitrary integers
i128 sumFloorDiv2(int64 a, int64 b, int64 ua, int64 ub) {
    int64 n = ub - ua;
    if (n <= 0) return 0;
    i128 A = a, B = (i128)a * ua + b;
    i128 qa = floorDiv2i(A), ra = A - 2 * qa; // ra in {0,1}
    i128 qb = floorDiv2i(B), rb = B - 2 * qb; // rb in {0,1}
    i128 ans = qa * (i128)n * (n - 1) / 2 + qb * (i128)n;
    ans += floor_sum(n, 2, ra, rb);
    return ans;
}
// sum_{u=ua}^{ub-1} ceil((a*u + b) / 2)
i128 sumCeilDiv2(int64 a, int64 b, int64 ua, int64 ub) { return -sumFloorDiv2(-a, -b, ua, ub); }

// ---------- segment tree over compressed w ----------
struct SegTree {
    int L = 0;                    // number of leaves; coords has L+1 entries
    vector<int64> C;              // compressed coordinates
    vector<int> cnt;              // lazy cover count
    vector<int64> s1, dd;         // covered length / parity balance
    vector<int64> fullS1, fullD;  // static stats if fully covered
    vector<char> full;            // fully covered flag
    SegTree() {}
    explicit SegTree(const vector<int64> &coords) { init(coords); }
    void init(const vector<int64> &coords) {
        C = coords;
        L = (int)C.size() - 1;
        int sz = 4 * max(1, L) + 4;
        cnt.assign(sz, 0); s1.assign(sz, 0); dd.assign(sz, 0);
        fullS1.assign(sz, 0); fullD.assign(sz, 0); full.assign(sz, 0);
        if (L > 0) build(1, 0, L - 1);
    }
    void build(int node, int l, int r) {
        if (l == r) {
            fullS1[node] = C[l + 1] - C[l];
            fullD[node] = parityBalance(C[l], C[l + 1] - 1);
            return;
        }
        int mid = (l + r) / 2;
        build(node * 2, l, mid); build(node * 2 + 1, mid + 1, r);
        fullS1[node] = fullS1[node * 2] + fullS1[node * 2 + 1];
        fullD[node] = fullD[node * 2] + fullD[node * 2 + 1];
    }
    void pull(int node, int l, int r) {
        if (cnt[node] > 0) { s1[node] = fullS1[node]; dd[node] = fullD[node]; full[node] = 1; }
        else if (l == r) { s1[node] = 0; dd[node] = 0; full[node] = 0; }
        else {
            s1[node] = s1[node * 2] + s1[node * 2 + 1];
            dd[node] = dd[node * 2] + dd[node * 2 + 1];
            full[node] = full[node * 2] && full[node * 2 + 1];
        }
    }
    void update(int node, int l, int r, int ql, int qr, int delta) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { cnt[node] += delta; pull(node, l, r); return; }
        int mid = (l + r) / 2;
        update(node * 2, l, mid, ql, qr, delta);
        update(node * 2 + 1, mid + 1, r, ql, qr, delta);
        pull(node, l, r);
    }
    void update(int64 A, int64 B, int delta) { // inclusive [A,B]; A,B are coords
        int l = lower_bound(C.begin(), C.end(), A) - C.begin();
        int r = lower_bound(C.begin(), C.end(), B + 1) - C.begin() - 1;
        if (l <= r && L > 0) update(1, 0, L - 1, l, r, delta);
    }
    // covered (S1, D) over full leaves [l, r]
    pair<int64, int64> rangeLeaves(int node, int nl, int nr, int l, int r) {
        if (r < nl || nr < l) return {0, 0};
        if (l <= nl && nr <= r) return {s1[node], dd[node]};
        int mid = (nl + nr) / 2;
        auto a = rangeLeaves(node * 2, nl, mid, l, r);
        auto b = rangeLeaves(node * 2 + 1, mid + 1, nr, l, r);
        return {a.first + b.first, a.second + b.second};
    }
    // contribution of one leaf clipped to [p,q]
    pair<int64, int64> leafPartial(int leaf, int64 p, int64 q) {
        if (!pointCovered(leaf)) return {0, 0};
        int64 lo = max(p, C[leaf]), hi = min(q, C[leaf + 1] - 1);
        if (lo > hi) return {0, 0};
        return {hi - lo + 1, parityBalance(lo, hi)};
    }
    // covered (S1, D) over arbitrary w range [p,q]
    pair<int64, int64> query(int64 p, int64 q) {
        if (p > q || L == 0) return {0, 0};
        if (q < C[0] || p > C[L] - 1) return {0, 0};
        int l = (p < C[0]) ? 0 : int(upper_bound(C.begin(), C.end(), p) - C.begin()) - 1;
        int r = (q > C[L] - 1) ? L - 1 : int(upper_bound(C.begin(), C.end(), q) - C.begin()) - 1;
        pair<int64, int64> res{0, 0};
        if (l + 1 <= r - 1) {
            auto mid = rangeLeaves(1, 0, L - 1, l + 1, r - 1);
            res.first += mid.first; res.second += mid.second;
        }
        auto a = leafPartial(l, p, q);
        res.first += a.first; res.second += a.second;
        if (r != l) {
            auto b = leafPartial(r, p, q);
            res.first += b.first; res.second += b.second;
        }
        return res;
    }
    bool pointCovered(int idx) {
        int node = 1, l = 0, r = L - 1, acc = 0;
        while (true) {
            acc += cnt[node];
            if (l == r) break;
            int mid = (l + r) / 2;
            if (idx <= mid) { node = node * 2; r = mid; }
            else { node = node * 2 + 1; l = mid + 1; }
        }
        return acc > 0;
    }
    // rightmost uncovered leaf in [0, bound), -1 if none
    int prevGap(int node, int l, int r, int bound) {
        if (l >= bound || full[node]) return -1;
        if (l == r) return l;
        int mid = (l + r) / 2;
        int right = prevGap(node * 2 + 1, mid + 1, r, bound);
        if (right != -1) return right;
        return prevGap(node * 2, l, mid, bound);
    }
    // leftmost uncovered leaf in (bound, L), -1 if none
    int nextGap(int node, int l, int r, int bound) {
        if (r <= bound || full[node]) return -1;
        if (l == r) return l;
        int mid = (l + r) / 2;
        int left = nextGap(node * 2, l, mid, bound);
        if (left != -1) return left;
        return nextGap(node * 2 + 1, mid + 1, r, bound);
    }
};

struct Interval { int64 A, B; };
// merged covered interval containing point p, if p is covered
optional<Interval> findInterval(SegTree &st, int64 p) {
    if (st.L == 0) return nullopt;
    if (p < st.C[0] || p > st.C[st.L] - 1) return nullopt;
    int leaf = int(upper_bound(st.C.begin(), st.C.end(), p) - st.C.begin()) - 1;
    if (!st.pointCovered(leaf)) return nullopt;
    int gl = st.prevGap(1, 0, st.L - 1, leaf);
    int64 A = (gl == -1) ? st.C[0] : st.C[gl + 1];
    int gr = st.nextGap(1, 0, st.L - 1, leaf);
    int64 B = (gr == -1) ? st.C[st.L] - 1 : st.C[gr] - 1;
    return Interval{A, B};
}

// ---------- problem state ----------
int64 Gn;
struct Peak { int64 x, y, h; };
vector<Peak> peaks;

// sum over rows u in [ua,ub) of covered points of a fixed set with stats (S1,D)
inline i128 parityAgg(int64 S1, int64 D, int64 E, int64 O) {
    return ((i128)(E + O) * S1 + (i128)(E - O) * D) / 2;
}

// Points of the covered set with w < tau(u), tau(u) = c + sigma*u, sigma in {-1,+1},
// summed over rows [ua, ub). Classification is constant across the slab.
i128 belowSum(SegTree &st, int64 sigma, int64 c, int64 ua, int64 ub, int64 E, int64 O) {
    int64 ta = c + sigma * ua;
    optional<Interval> strad;
    auto iv1 = findInterval(st, ta - 1);
    if (iv1 && iv1->B >= ta) strad = iv1;
    else if (sigma == +1) {
        auto iv2 = findInterval(st, ta);
        if (iv2 && iv2->A == ta) strad = iv2;
    }
    if (strad) {
        auto pq = st.query(-INF64, strad->A - 1);
        i128 res = parityAgg(pq.first, pq.second, E, O);
        // straddling part: #{ w in [A, tau(u)-1], w%2 == u%2 }
        //   = floor((tau(u)-1-u)/2) - ceil((A-u)/2) + 1, tau(u)-1-u = (c-1) + (sigma-1)u
        res += sumFloorDiv2(sigma - 1, c - 1, ua, ub);
        res -= sumCeilDiv2(-1, strad->A, ua, ub);
        res += (ub - ua);
        return res;
    }
    auto pq = st.query(-INF64, ta - 1);
    return parityAgg(pq.first, pq.second, E, O);
}

// Points of the covered set with w > tau(u), summed over rows [ua, ub).
i128 aboveSum(SegTree &st, int64 sigma, int64 c, int64 ua, int64 ub, int64 E, int64 O) {
    int64 ta = c + sigma * ua;
    optional<Interval> strad;
    auto iv1 = findInterval(st, ta + 1);
    if (iv1 && iv1->A <= ta) strad = iv1;
    else if (sigma == -1) {
        auto iv2 = findInterval(st, ta);
        if (iv2 && iv2->B == ta) strad = iv2;
    } else { // sigma == +1: interval starting exactly at ta+1 straddles from row ua on
        auto iv2 = findInterval(st, ta + 1);
        if (iv2 && iv2->A == ta + 1) strad = iv2;
    }
    if (strad) {
        auto pq = st.query(strad->B + 1, INF64);
        i128 res = parityAgg(pq.first, pq.second, E, O);
        // straddling part: #{ w in [tau(u)+1, B], w%2 == u%2 }
        //   = floor((B-u)/2) - ceil((tau(u)+1-u)/2) + 1, tau(u)+1-u = (c+1) + (sigma-1)u
        res += sumFloorDiv2(-1, strad->B, ua, ub);
        res -= sumCeilDiv2(sigma - 1, c + 1, ua, ub);
        res += (ub - ua);
        return res;
    }
    auto pq = st.query(ta + 1, INF64);
    return parityAgg(pq.first, pq.second, E, O);
}

// exact #{cells : h(cell) >= v}, v >= 1
int64 countGE(int64 v) {
    struct Sq { int64 ulo, uhi, A, B; };
    vector<Sq> sqs;
    vector<int64> coords;
    sqs.reserve(peaks.size());
    coords.reserve(2 * peaks.size() + 2);
    for (auto &p : peaks) {
        if (p.h < v) continue;
        int64 r = p.h - v;
        int64 uu = p.x + p.y, ww = p.x - p.y;
        Sq s{uu - r, uu + r, ww - r, ww + r};
        sqs.push_back(s);
        coords.push_back(s.A);
        coords.push_back(s.B + 1);
    }
    if (sqs.empty()) return 0;
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());
    SegTree st(coords);

    int64 N = Gn;
    int64 ULO = 2, UHI = 2 * N; // rows u in [2, 2N]
    vector<int64> bnd = {ULO, UHI + 1, N + 1, N + 2};
    struct Act { int64 u; int id; int delta; };
    vector<Act> acts;
    for (int i = 0; i < (int)sqs.size(); i++) {
        auto &s = sqs[i];
        int64 au = max(s.ulo, ULO), du = min(s.uhi, UHI) + 1;
        if (au > UHI || du <= ULO) continue;
        acts.push_back({au, i, +1});
        acts.push_back({du, i, -1});
        bnd.push_back(au);
        bnd.push_back(du);
        // Crossings of the window lines with the critical values of this square.
        // Below line (wlo): classification changes at tau = A and tau = B+1;
        // tau = B+2 is also needed in phase 2 (sigma=+1) as a guard for the
        // straddling-interval floor sum. Above line (whi): changes at
        // tau = A-1 and tau = B.
        int64 A = s.A, B = s.B;
        int64 cand[9] = {
            2 - A, 1 - B,                                       // wlo phase 1 (2-u = t): t in {A, B+1}
            A + 2 * N, B + 1 + 2 * N, B + 2 + 2 * N,            // wlo phase 2 (u-2N = t): t in {A, B+1, B+2}
            A + 1, B + 2,                                       // whi phase 1 (u-2 = t): t in {A-1, B}
            2 * N - A + 1, 2 * N - B                            // whi phase 2 (2N-u = t): t in {A-1, B}
        };
        for (int64 cu : cand) {
            if (cu < au || cu > du) continue;
            if (cu < ULO || cu > UHI + 1) continue;
            bnd.push_back(cu);
        }
    }
    sort(bnd.begin(), bnd.end());
    bnd.erase(unique(bnd.begin(), bnd.end()), bnd.end());
    sort(acts.begin(), acts.end(), [](const Act &a, const Act &b) { return a.u < b.u; });

    i128 total = 0;
    size_t ai = 0;
    for (size_t k = 0; k + 1 < bnd.size(); k++) {
        int64 ua = bnd[k], ub = min(bnd[k + 1], UHI + 1);
        if (ua > UHI) break;
        if (ua >= ub) continue;
        while (ai < acts.size() && acts[ai].u <= ua) {
            st.update(sqs[acts[ai].id].A, sqs[acts[ai].id].B, acts[ai].delta);
            ai++;
        }
        if (st.s1[1] == 0) continue;
        int64 E = countParity(ua, ub - 1, 0); // #even rows
        int64 O = (ub - ua) - E;
        i128 full = parityAgg(st.s1[1], st.dd[1], E, O);
        i128 below, above;
        if (ua <= N + 1) { // phase 1: wlo = 2-u, whi = u-2
            below = belowSum(st, -1, 2, ua, ub, E, O);
            above = aboveSum(st, +1, -2, ua, ub, E, O);
        } else {           // phase 2: wlo = u-2N, whi = 2N-u
            below = belowSum(st, +1, -2 * N, ua, ub, E, O);
            above = aboveSum(st, -1, 2 * N, ua, ub, E, O);
        }
        total += full - below - above;
    }
    return (int64)total;
}

int64 solve() {
    if (peaks.empty()) return 0;
    int64 Hmax = 0;
    for (auto &p : peaks) Hmax = max(Hmax, p.h);
    int64 T = Gn * Gn;
    int64 target = T / 2; // floor
    if (countGE(1) <= target) return 0; // most cells are 0: median is 0
    int64 lo = 2, hi = Hmax + 1; // countGE(hi) = 0 <= target
    while (lo < hi) {
        int64 mid = lo + (hi - lo) / 2;
        if (countGE(mid) <= target) hi = mid;
        else lo = mid + 1;
    }
    return lo - 1;
}

#ifndef LOCAL_TEST_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int64 M;
    if (!(cin >> Gn >> M)) return 0;
    peaks.reserve(M);
    for (int64 i = 0; i < M; i++) {
        Peak p; cin >> p.x >> p.y >> p.h;
        peaks.push_back(p);
    }
    cout << solve() << "\n";
    return 0;
}
#endif
