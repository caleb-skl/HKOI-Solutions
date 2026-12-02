// M1611 Alice and Geometry Problem
// A square (side s) stuck to a rectangle (a x b, a < b) along
// the longest possible shared segment has perimeter
// 4s + 2(a + b) - 2*min(s, b) and area s^2 + a*b (the minimum
// perimeter is what the samples pin down: e.g. s = 5 with a
// 1 x 4 rectangle has perimeter 22, not 20).  For a fixed
// rectangle the perimeter is increasing in s, so its best
// square for any limit is a predecessor query.  Rectangles are
// first pruned by 3D dominance (u = a + b, a*b, b): if
// u1 <= u2, a1*b1 >= a2*b2 and b1 >= b2 then rectangle 1 is at
// least as good as rectangle 2 with every square (the mixed
// case follows from a1 <= a2 and u1 - a2 <= b2).  Then either
// all candidate (perimeter, area) pairs of surviving
// rectangles are generated and reduced to a skyline answered
// by binary search, or each query is evaluated directly over
// the surviving rectangles -- whichever is cheaper.
#include <bits/stdc++.h>
using namespace std;

struct Rect {
    long long a, b, u, ab;
};

struct FenwickMax {
    int n;
    vector<long long> bit;
    FenwickMax(int n = 0): n(n), bit(n + 1, -1) {}
    void update(int idx, long long val) {
        for (; idx <= n; idx += idx & -idx) bit[idx] = max(bit[idx], val);
    }
    long long query(int idx) const {
        long long r = -1;
        for (; idx > 0; idx -= idx & -idx) r = max(r, bit[idx]);
        return r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> sq(N);
    for (int i = 0; i < N; i++) cin >> sq[i];
    vector<Rect> rects(M);
    for (int i = 0; i < M; i++) {
        long long a, b;
        cin >> a >> b;
        rects[i] = {a, b, a + b, a * b};
    }
    int Q;
    cin >> Q;
    vector<long long> queries(Q);
    for (int i = 0; i < Q; i++) cin >> queries[i];

    sort(sq.begin(), sq.end());
    sq.erase(unique(sq.begin(), sq.end()), sq.end());

    // ---- Pareto-prune rectangles ----
    sort(rects.begin(), rects.end(), [](const Rect& x, const Rect& y) {
        if (x.u != y.u) return x.u < y.u;
        if (x.ab != y.ab) return x.ab > y.ab;
        return x.b > y.b;
    });
    vector<long long> allB;
    for (auto& r : rects) allB.push_back(r.b);
    sort(allB.begin(), allB.end());
    allB.erase(unique(allB.begin(), allB.end()), allB.end());
    int BN = (int)allB.size();
    FenwickMax ft(BN);
    // reversed index: b larger -> index smaller; suffix max over b' >= b
    auto revIdx = [&](long long b) {
        int pos = lower_bound(allB.begin(), allB.end(), b) - allB.begin(); // 0-based ascending
        return BN - pos; // larger b -> smaller revIdx; b' >= b  <=>  revIdx' <= revIdx
    };
    vector<Rect> surv;
    for (int i = 0; i < M; ) {
        int j = i;
        while (j < M && rects[j].u == rects[i].u) j++;
        // group [i, j): sort by b desc, ab desc for internal dominance
        sort(rects.begin() + i, rects.begin() + j, [](const Rect& x, const Rect& y) {
            if (x.b != y.b) return x.b > y.b;
            return x.ab > y.ab;
        });
        vector<Rect> keep;
        long long runMax = -1;
        for (int k = i; k < j; k++) {
            Rect& r = rects[k];
            long long ext = ft.query(revIdx(r.b)); // max ab among u' < u, b' >= b
            if (ext >= r.ab || runMax >= r.ab) {
                // dominated
            } else {
                keep.push_back(r);
            }
            runMax = max(runMax, r.ab);
        }
        for (auto& r : keep) {
            ft.update(revIdx(r.b), r.ab);
            surv.push_back(r);
        }
        i = j;
    }

    vector<long long> ans(Q, 0);
    long long pairEst = (long long)surv.size() * (long long)sq.size();
    const long long GEN_LIMIT = 6000000LL; // pairs kept in memory (~100 MB)
    if (pairEst <= GEN_LIMIT) {
        // ---- generate all pairs, build skyline ----
        vector<pair<long long, long long>> pairs;
        pairs.reserve((size_t)pairEst);
        for (auto& r : surv) {
            for (long long s : sq) {
                long long per = 4 * s + 2 * r.u - 2 * min(s, r.b);
                long long area = s * s + r.ab;
                pairs.push_back({per, area});
            }
        }
        sort(pairs.begin(), pairs.end(), [](auto& x, auto& y) {
            if (x.first != y.first) return x.first < y.first;
            return x.second > y.second;
        });
        vector<long long> skyP, skyA;
        long long best = -1;
        for (auto& pr : pairs) {
            if (pr.second > best) {
                best = pr.second;
                skyP.push_back(pr.first);
                skyA.push_back(pr.second);
            }
        }
        for (int i = 0; i < Q; i++) {
            long long p = queries[i];
            int idx = (int)(upper_bound(skyP.begin(), skyP.end(), p) - skyP.begin()) - 1;
            ans[i] = (idx >= 0 ? skyA[idx] : 0);
        }
    } else {
        // ---- per-query evaluation over surviving rectangles ----
        auto pred = [&](long long lim) -> long long {
            int idx = (int)(upper_bound(sq.begin(), sq.end(), lim) - sq.begin()) - 1;
            return idx >= 0 ? sq[idx] : -1;
        };
        for (int i = 0; i < Q; i++) {
            long long p = queries[i];
            long long p2 = p / 2;
            long long bestA = 0;
            for (auto& r : surv) {
                // case 1: s <= b, perimeter 2(s + u) <= p
                long long lim = p2 - r.u;
                if (lim >= sq[0]) {
                    long long s1 = pred(min(r.b, lim));
                    if (s1 > 0) bestA = max(bestA, s1 * s1 + r.ab);
                }
                // case 2: s > b, perimeter 4s + 2a <= p
                if (p >= 2 * r.a) {
                    long long lim2 = (p - 2 * r.a) / 4;
                    long long s2 = pred(lim2);
                    if (s2 > r.b) bestA = max(bestA, s2 * s2 + r.ab);
                }
            }
            ans[i] = bestA;
        }
    }
    for (int i = 0; i < Q; i++) cout << ans[i] << "\n";
    return 0;
}
