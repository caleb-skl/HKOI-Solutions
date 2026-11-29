#include <bits/stdc++.h>
using namespace std;

// M2431 Hyper Pawn (C++20 function task). The minimum number of
// king moves from start to target is the Chebyshev distance D.
// Along the major axis (|dx| >= |dy|, say) every shortest route
// advances by exactly 1 per move, so a black pawn at major
// coordinate t can be taken only at time t, and only if its minor
// coordinate lies in the reachable interval at time t (the
// intersection of the start and target Chebyshev cones). Candidate
// pawns become events (t, u); a route visiting events in time order
// needs |u - u'| <= t - t' between consecutive visits, i.e.
// u' - t' >= u - t and u' + t' <= u + t: a two-dimensional dominance
// maximum, evaluated group by group (equal t) with a segment tree
// over u - t whose nodes hold Fenwick trees over u + t. The answer
// adds 1 for the target pawn itself.

struct SegTree2D {
    int n;
    vector<vector<long long>> coords; // sorted B values per node
    vector<vector<int>> bit;          // Fenwick (prefix max) per node
    SegTree2D() {}
    SegTree2D(const vector<pair<long long, long long>> &pts) { build(pts); }
    void build(const vector<pair<long long, long long>> &pts) {
        n = 1;
        while (n < (int)pts.size()) n *= 2;
        coords.assign(2 * n, {});
        for (auto &p : pts) {
            int idx = (int)(lower_bound(xs.begin(), xs.end(), p.first) - xs.begin());
            for (int v = idx + n; v >= 1; v >>= 1) coords[v].push_back(p.second);
        }
        bit.assign(2 * n, {});
        for (int v = 1; v < 2 * n; v++) {
            auto &c = coords[v];
            sort(c.begin(), c.end());
            c.erase(unique(c.begin(), c.end()), c.end());
            bit[v].assign(c.size() + 1, 0);
        }
    }
    vector<long long> xs;
    void prepareXs(const vector<pair<long long, long long>> &pts) {
        xs.clear();
        for (auto &p : pts) xs.push_back(p.first);
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
    }
    void pointUpdate(long long A, long long B, int val) {
        int idx = (int)(lower_bound(xs.begin(), xs.end(), A) - xs.begin());
        for (int v = idx + n; v >= 1; v >>= 1) {
            const auto &c = coords[v];
            int i = (int)(lower_bound(c.begin(), c.end(), B) - c.begin()) + 1;
            auto &b = bit[v];
            for (; i < (int)b.size(); i += i & -i) b[i] = max(b[i], val);
        }
    }
    // max over A' >= A, B' <= B
    int rangeQuery(long long A, long long B) {
        int l = (int)(lower_bound(xs.begin(), xs.end(), A) - xs.begin()) + n;
        int r = n + (int)xs.size() - 1;
        int res = 0;
        while (l <= r) {
            if (l % 2 == 1) res = max(res, nodeQuery(l++, B));
            if (r % 2 == 0) res = max(res, nodeQuery(r--, B));
            l >>= 1; r >>= 1;
        }
        return res;
    }
    int nodeQuery(int v, long long B) {
        const auto &c = coords[v];
        int i = (int)(upper_bound(c.begin(), c.end(), B) - c.begin());
        int res = 0;
        auto &b = bit[v];
        for (; i > 0; i -= i & -i) res = max(res, b[i]);
        return res;
    }
};

pair<int, int> pawn(int N, vector<int> X, vector<int> Y) {
    long long x0 = X[0], y0 = Y[0], x1 = X[N - 1], y1 = Y[N - 1];
    long long dx = x1 - x0, dy = y1 - y0;
    long long adx = llabs(dx), ady = llabs(dy);
    long long D = max(adx, ady);
    int majorAxis = (adx >= ady) ? 0 : 1;
    long long dmaj = max(adx, ady), dmin = min(adx, ady);
    long long smaj = (majorAxis == 0) ? (dx >= 0 ? 1 : -1) : (dy >= 0 ? 1 : -1);
    long long smin = (majorAxis == 0) ? (dy >= 0 ? 1 : -1) : (dx >= 0 ? 1 : -1);
    struct Ev { long long t, A, B; int dp = 1; };
    vector<Ev> evs;
    for (int i = 1; i < N - 1; i++) {
        long long maj = (majorAxis == 0) ? (X[i] - x0) * smaj : (Y[i] - y0) * smaj;
        long long mnr = (majorAxis == 0) ? (Y[i] - y0) * smin : (X[i] - x0) * smin;
        if (maj < 0 || maj > dmaj) continue;
        long long lo = max(-maj, dmin - (dmaj - maj));
        long long hi = min(maj, dmin + (dmaj - maj));
        if (mnr < lo || mnr > hi) continue;
        evs.push_back({maj, mnr - maj, mnr + maj, 1});
    }
    if (evs.empty()) return {(int)D, 1};
    sort(evs.begin(), evs.end(), [](const Ev &a, const Ev &b) { return a.t < b.t; });
    vector<pair<long long, long long>> pts;
    for (auto &e : evs) pts.push_back({e.A, e.B});
    SegTree2D seg;
    seg.prepareXs(pts);
    seg.build(pts);
    int best = 0;
    size_t i = 0;
    while (i < evs.size()) {
        size_t j = i;
        while (j < evs.size() && evs[j].t == evs[i].t) j++;
        for (size_t k = i; k < j; k++) {
            int prev = seg.rangeQuery(evs[k].A, evs[k].B);
            evs[k].dp = prev + 1;
            best = max(best, evs[k].dp);
        }
        for (size_t k = i; k < j; k++) seg.pointUpdate(evs[k].A, evs[k].B, evs[k].dp);
        i = j;
    }
    return {(int)D, best + 1};
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> X(N), Y(N);
    for (int i = 0; i < N; i++) cin >> X[i] >> Y[i];
    auto ans = pawn(N, X, Y);
    cout << ans.first << "\n" << ans.second << "\n";
    return 0;
}
#endif
