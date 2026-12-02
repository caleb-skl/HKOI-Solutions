// M0812 Learning Statistics
// Reconstruct a list of N integers (N odd) with given mean A
// (so the sum is A * N), median D and unique mode v, or print
// "No solution!".  Output values may be any 32-bit integers.
//
// Structure of the search: choose the mode count c (c >= 2; the
// case N = 1 is separate).  In sorted order the median slot
// holds D.  If v < D all c copies of v sit in the h = (N-1)/2
// slots below the median (so c <= h); if v > D they sit above;
// if v = D the block of v's covers the median slot.  The other
// slots are filled with pairwise distinct values different from
// v (and from D when v != D, keeping D's count at 1), l of them
// on the low side (values <= D) and r on the high side (>= D).
// A side with s >= 2 slots can achieve any sum up to its
// maximum (low side) or from its minimum (high side): start
// from the extreme ladder of allowed values and distribute the
// deficit/surplus over the two loosest values, with a small
// search to step around the forbidden values v and D.  A side
// with one slot forces that value; the split of the remaining
// sum between the sides is chosen to respect the forced sides.
// Every assembled list is verified (size, median, sum, unique
// mode, 32-bit range) before being printed, so a failed
// construction simply moves the search on.  One case is not
// covered: solutions where D itself must occur more than once
// while v != D (D's count is kept at 1 here).
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 I32MIN = -2147483648LL, I32MAX = 2147483647LL;

static i64 A, D, v, N, h, S;

static bool allowedLow(i64 x) {
    return x <= D && x != v && (v == D || x != D) && x >= I32MIN;
}
static bool allowedHigh(i64 x) {
    return x >= D && x != v && (v == D || x != D) && x <= I32MAX;
}
// the l largest allowed low values, ascending; and their sum
static vector<i64> ladderLow(int l, i64& sum) {
    vector<i64> a;
    sum = 0;
    for (i64 x = D; (int)a.size() < l && x >= I32MIN; x--) {
        if (allowedLow(x)) { a.push_back(x); sum += x; }
    }
    reverse(a.begin(), a.end());
    return a;
}
static vector<i64> ladderHigh(int r, i64& sum) {
    vector<i64> a;
    sum = 0;
    for (i64 x = D; (int)a.size() < r && x <= I32MAX; x++) {
        if (allowedHigh(x)) { a.push_back(x); sum += x; }
    }
    return a;
}

static optional<vector<i64>> buildLow(int l, i64 sigma) {
    if (l == 0) {
        if (sigma == 0) return vector<i64>{};
        return nullopt;
    }
    if (l == 1) {
        if (allowedLow(sigma)) return vector<i64>{sigma};
        return nullopt;
    }
    i64 maxSum;
    vector<i64> a = ladderLow(l, maxSum);
    if ((int)a.size() < l) return nullopt;
    i64 delta = maxSum - sigma;
    if (delta < 0) return nullopt;
    vector<i64> d0cands;
    for (int t = 0; t <= 8; t++) d0cands.push_back(delta - t);
    for (int t = 0; t <= 2; t++) {
        d0cands.push_back(a[0] - v - 1 - t);
        d0cands.push_back(a[0] - v + 1 - t);
    }
    for (i64 d0 : d0cands) {
        i64 d1 = delta - d0;
        if (d0 < 0 || d1 < 0) continue;
        i64 x0 = a[0] - d0, x1 = a[1] - d1;
        if (!allowedLow(x0) || !allowedLow(x1)) continue;
        if (!(x0 < x1)) continue;
        if (l > 2 && !(x1 < a[2])) continue;
        a[0] = x0; a[1] = x1;
        return a;
    }
    return nullopt;
}

static optional<vector<i64>> buildHigh(int r, i64 sigma) {
    if (r == 0) {
        if (sigma == 0) return vector<i64>{};
        return nullopt;
    }
    if (r == 1) {
        if (allowedHigh(sigma)) return vector<i64>{sigma};
        return nullopt;
    }
    i64 minSum;
    vector<i64> b = ladderHigh(r, minSum);
    if ((int)b.size() < r) return nullopt;
    i64 gamma = sigma - minSum;
    if (gamma < 0) return nullopt;
    int top = r - 1, sec = r - 2;
    vector<i64> eTopCands;
    for (int t = 0; t <= 8; t++) eTopCands.push_back(gamma - t);
    for (int t = 0; t <= 2; t++) {
        eTopCands.push_back(v + 1 - b[top] - t);
        eTopCands.push_back(v - 1 - b[top] - t);
    }
    for (i64 eTop : eTopCands) {
        i64 eSec = gamma - eTop;
        if (eTop < 0 || eSec < 0) continue;
        i64 y1 = b[top] + eTop, y0 = b[sec] + eSec;
        if (!allowedHigh(y0) || !allowedHigh(y1)) continue;
        if (!(y0 < y1)) continue;
        if (r > 2 && !(b[r - 3] < y0)) continue;
        b[top] = y1; b[sec] = y0;
        return b;
    }
    return nullopt;
}

// Try to fill l low slots and r high slots with total sum R.
static optional<pair<vector<i64>, vector<i64>>> fillSides(int l, int r, i64 R) {
    if (l == 0) {
        auto hi = buildHigh(r, R);
        if (hi) return make_pair(vector<i64>{}, *hi);
        return nullopt;
    }
    if (r == 0) {
        auto lo = buildLow(l, R);
        if (lo) return make_pair(*lo, vector<i64>{});
        return nullopt;
    }
    if (l == 1 && r == 1) {
        i64 base = min(D - 1, R - D);
        for (int t = 0; t <= 10; t++) {
            i64 cand = base - t;
            if (allowedLow(cand) && allowedHigh(R - cand)) {
                return make_pair(vector<i64>{cand}, vector<i64>{R - cand});
            }
        }
        return nullopt;
    }
    if (l == 1) {
        i64 minH;
        ladderHigh(r, minH);
        i64 start = min(D - 1, R - minH);
        for (int t = 0; t <= 10; t++) {
            i64 cand = start - t;
            if (!allowedLow(cand)) continue;
            auto hi = buildHigh(r, R - cand);
            if (hi) return make_pair(vector<i64>{cand}, *hi);
        }
        return nullopt;
    }
    if (r == 1) {
        i64 maxL;
        ladderLow(l, maxL);
        i64 start = max(D + 1, R - maxL);
        for (int t = 0; t <= 10; t++) {
            i64 cand = start + t;
            if (!allowedHigh(cand)) continue;
            auto lo = buildLow(l, R - cand);
            if (lo) return make_pair(*lo, vector<i64>{cand});
        }
        return nullopt;
    }
    i64 maxL, minH;
    ladderLow(l, maxL);
    ladderHigh(r, minH);
    i64 Rlow = min(maxL, R - minH);
    auto lo = buildLow(l, Rlow);
    if (!lo) return nullopt;
    auto hi = buildHigh(r, R - Rlow);
    if (!hi) return nullopt;
    return make_pair(*lo, *hi);
}

static bool verify(const vector<i64>& xs, int c) {
    if ((i64)xs.size() != N) return false;
    vector<i64> s = xs;
    sort(s.begin(), s.end());
    if (s[h] != D) return false;
    i64 sum = 0;
    for (i64 x : s) {
        sum += x;
        if (x < I32MIN || x > I32MAX) return false;
    }
    if (sum != S) return false;
    map<i64, int> cnt;
    for (i64 x : s) cnt[x]++;
    if (cnt[v] != c) return false;
    for (auto& kv : cnt) if (kv.first != v && kv.second >= c) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> A >> D >> v >> N)) return 0;
    if (N % 2 == 0) {
        cout << "No solution!\n";
        return 0;
    }
    if (N == 1) {
        if (A == D && D == v) cout << A << "\n";
        else cout << "No solution!\n";
        return 0;
    }
    h = (N - 1) / 2;
    S = A * N;
    struct Layout { int c, l, r; i64 fixed; };
    vector<Layout> layouts;
    if (v < D) {
        for (int c = 2; c <= h; c++) layouts.push_back({c, (int)h - c, (int)h, c * v + D});
    } else if (v > D) {
        for (int c = 2; c <= h; c++) layouts.push_back({c, (int)h, (int)h - c, c * v + D});
    } else {
        for (int c = 2; c <= N; c++) {
            int lo = max(0, (int)(c - 1 - h)), hi = min((int)h, c - 1);
            for (int clow = lo; clow <= hi; clow++) {
                int chigh = c - 1 - clow;
                layouts.push_back({c, (int)h - clow, (int)h - chigh, c * v});
            }
        }
    }
    for (const Layout& L : layouts) {
        i64 R = S - L.fixed;
        auto filled = fillSides(L.l, L.r, R);
        if (!filled) continue;
        vector<i64> xs;
        for (int i = 0; i < L.c; i++) xs.push_back(v);
        if (v != D) xs.push_back(D);
        for (i64 x : filled->first) xs.push_back(x);
        for (i64 x : filled->second) xs.push_back(x);
        if (!verify(xs, L.c)) continue;
        sort(xs.begin(), xs.end());
        for (i64 i = 0; i < N; i++) {
            if (i) cout << ' ';
            cout << xs[(size_t)i];
        }
        cout << "\n";
        return 0;
    }
    cout << "No solution!\n";
    return 0;
}
