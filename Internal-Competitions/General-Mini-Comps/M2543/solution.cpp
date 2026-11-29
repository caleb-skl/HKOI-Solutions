#include <bits/stdc++.h>
using namespace std;

// M2543 Bar Chart (file I/O: barchart.in / barchart.out; stdin/stdout
// are used when barchart.in is absent). Squares rest on the bottom
// line of the chart, may span several adjacent bars, must not overlap,
// and a square of side s spanning bars l..l+s-1 needs every one of
// those bars to have height at least s (side lengths may repeat).
// dp[i] = best total using the first i bars:
//   dp[i] = max(dp[i-1], max over valid s of dp[i-s] + s^2),
// where "valid" means the minimum height over the last s bars is at
// least s. Validity in s is a prefix property (if length s works, so
// does s-1), so with S_i = largest valid length only one range
// maximum is needed: max over j in [i-S_i, i-1] of dp[j] + (i-j)^2
//   = i^2 + max_j ( (dp[j] + j^2) + (-2j) * i ),
// a maximum of lines (slope -2j, inserted in decreasing slope order)
// evaluated at increasing x = i. S_i comes from the monotone stack of
// suffix minima by binary search over its groups. The lines live in
// a fanout-8 segment tree over j whose nodes hold monotone convex
// hull trick deques.

struct Hull {
    struct Line { long long m, b; }; // y = m x + b
    vector<Line> d;
    size_t head = 0;
    static __int128 eval(const Line &ln, long long x) { return (__int128)ln.m * x + ln.b; }
    // lines added with decreasing slopes, queries with increasing x.
    // l2 is useless iff x(l1,l2) >= x(l2,l3).
    static bool bad(const Line &l1, const Line &l2, const Line &l3) {
        __int128 left = (__int128)(l2.b - l1.b) * (l2.m - l3.m);
        __int128 right = (__int128)(l3.b - l2.b) * (l1.m - l2.m);
        return left >= right;
    }
    void add_line(Line nw) {
        while (d.size() >= head + 2 && bad(d[d.size() - 2], d[d.size() - 1], nw))
            d.pop_back();
        d.push_back(nw);
    }
    long long query(long long x) {
        while (head + 1 < d.size() && eval(d[head + 1], x) >= eval(d[head], x))
            head++;
        return (long long)eval(d[head], x);
    }
    bool empty() const { return head >= d.size(); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ifstream fin("barchart.in");
    istream &in = fin ? fin : cin;
    ofstream fout;
    if (fin) fout.open("barchart.out");
    ostream &out = fin ? fout : cout;
    int N;
    if (!(in >> N)) return 0;
    vector<int> H(N + 1);
    for (int i = 1; i <= N; i++) in >> H[i];
    // fanout-8 segment tree over j in [0, N]; 0-based d-ary heap:
    // children of v are F*v+1 .. F*v+F; leaves start at index base.
    const int F = 8;
    int SZ = 1, D = 0;
    while (SZ < N + 1) { SZ *= F; D++; }
    long long base = 0, pw = 1;
    for (int i = 0; i < D; i++) { base += pw; pw *= F; }
    int totalNodes = (int)(base + SZ);
    vector<Hull> seg(totalNodes);
    auto seg_add = [&](int j, long long m, long long b) {
        int v = (int)base + j;
        while (true) {
            seg[v].add_line({m, b});
            if (v == 0) break;
            v = (v - 1) / F;
        }
    };
    function<long long(int, int, int, int, int, long long)> query_rec =
        [&](int v, int nl, int nr, int l, int r, long long x) -> long long {
            if (r < nl || nr < l) return LLONG_MIN / 4;
            if (l <= nl && nr <= r) {
                return seg[v].empty() ? LLONG_MIN / 4 : seg[v].query(x);
            }
            int step = (nr - nl + 1) / F;
            long long best = LLONG_MIN / 4;
            for (int c = 0; c < F; c++) {
                int cl = nl + c * step, cr = cl + step - 1;
                if (cr < l || cl > r) continue;
                best = max(best, query_rec(F * v + 1 + c, cl, cr, l, r, x));
            }
            return best;
        };
    // monotone stack of suffix minima: groups (min, length) stored
    // left-to-right; pref[k] = total length of the first k groups.
    vector<int> gMin; gMin.reserve(N);
    vector<int> gLen; gLen.reserve(N);
    vector<int> pref; pref.reserve(N + 1); pref.push_back(0);
    vector<long long> dp(N + 1, 0);
    seg_add(0, 0, 0); // j = 0: slope 0, intercept dp[0] + 0
    for (int i = 1; i <= N; i++) {
        int cnt = 1;
        while (!gMin.empty() && gMin.back() >= H[i]) {
            cnt += gLen.back();
            gMin.pop_back(); gLen.pop_back(); pref.pop_back();
        }
        gMin.push_back(H[i]); gLen.push_back(cnt); pref.push_back(pref.back() + cnt);
        // S_i: window minimum as a function of length s is a step
        // function given by the groups; validity (min >= s) is a
        // prefix property, and S_i = max over groups-from-the-right k
        // of min(cum_k, m_k); cum increases and m decreases in k, so
        // the crossing is found by binary search.
        int G = (int)gMin.size();
        int total = pref[G];
        auto cum = [&](int k) { return total - pref[G - k]; };
        auto mval = [&](int k) { return gMin[G - k]; };
        int lo = 1, hi = G, bestK = 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (cum(mid) <= mval(mid)) { bestK = mid; lo = mid + 1; }
            else hi = mid - 1;
        }
        long long S = 0;
        for (int k = max(1, bestK - 1); k <= min(G, bestK + 1); k++)
            S = max(S, (long long)min(cum(k), mval(k)));
        long long best = dp[i - 1];
        if (S >= 1) {
            long long q = query_rec(0, 0, SZ - 1, i - (int)S, i - 1, i);
            if (q > LLONG_MIN / 8) best = max(best, (long long)i * i + q);
        }
        dp[i] = best;
        seg_add(i, -2LL * i, dp[i] + (long long)i * i);
    }
    out << dp[N] << "\n";
    return 0;
}
