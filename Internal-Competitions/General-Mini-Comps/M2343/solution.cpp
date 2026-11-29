// M2343 The Chessmaster's Challenge
//
// A piece starts at checkpoint 1. A move takes it from i to any r > i
// and scores (E_i + ... + E_r) * V_r for the mover; the game ends when
// the piece reaches checkpoint N. Both players maximise their own
// score minus the opponent's.
//
// Let P be the prefix sums of E (P_0 = 0) and let f(i) be the best
// (player to move - opponent) difference from the state "piece at i",
// with f(N) = 0. A move i -> r gains (P_r - P_{i-1}) * V_r and hands
// the opponent the state r, so
//   f(i) = max_{r > i} [ (P_r * V_r - f(r)) - P_{i-1} * V_r ].
// For fixed r this is a line in x = P_{i-1} with slope -V_r and
// intercept P_r * V_r - f(r). Processing i = N-1 down to 1, lines are
// inserted in decreasing r order and each query point P_{i-1} is one of
// the prefix sums, so a Li Chao tree over the compressed query points
// gives O(N log N). All values fit in int64: |P| <= 10^11, each line
// evaluation is at most about 4 * 10^17 in absolute value.
//
// The answer is f(1): positive -> Alice wins by f(1), negative -> Bob
// wins by -f(1), zero -> Draw.
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll NEG = (ll)-4e18;

struct Line {
    ll m = 0;        // slope
    ll b = NEG;      // intercept; NEG marks "no line"
    ll at(ll x) const { return b == NEG ? NEG : m * x + b; }
};

// Li Chao tree over compressed x-coordinates xs[0..n-1].
struct LiChao {
    int n;
    vector<Line> seg;
    const vector<ll>* xs;
    LiChao(const vector<ll>& xs_) : xs(&xs_) {
        n = (int)xs_.size();
        seg.assign(4 * max(1, n), Line());
    }
    void add_line(Line nw) { add_line(1, 0, n - 1, nw); }
    void add_line(int node, int l, int r, Line nw) {
        int mid = (l + r) >> 1;
        ll xl = (*xs)[l], xm = (*xs)[mid], xr = (*xs)[r];
        Line cur = seg[node];
        // At xm, keep the better line in seg[node].
        if (nw.at(xm) > cur.at(xm)) {
            swap(seg[node], nw);
            cur = seg[node];  // now cur is the better-at-xm line (stored)
            // nw is the displaced line; it can only win on one side.
        } else {
            seg[node] = cur;
        }
        if (l == r) return;
        if (nw.at(xl) > seg[node].at(xl))
            add_line(node << 1, l, mid, nw);
        else if (nw.at(xr) > seg[node].at(xr))
            add_line(node << 1 | 1, mid + 1, r, nw);
    }
    ll query(ll x) const {
        int idx = lower_bound(xs->begin(), xs->end(), x) - xs->begin();
        return query(1, 0, n - 1, idx, x);
    }
    ll query(int node, int l, int r, int idx, ll x) const {
        ll res = seg[node].at(x);
        if (l == r) return res;
        int mid = (l + r) >> 1;
        if (idx <= mid) return max(res, query(node << 1, l, mid, idx, x));
        return max(res, query(node << 1 | 1, mid + 1, r, idx, x));
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("chessmasters.in", "r", stdin)) return 0;
    if (!freopen("chessmasters.out", "w", stdout)) return 0;

    int N;
    if (!(cin >> N)) return 0;
    vector<ll> E(N + 1), V(N + 1);
    for (int i = 1; i <= N; i++) cin >> E[i];
    for (int i = 1; i <= N; i++) cin >> V[i];

    vector<ll> P(N + 1, 0);
    for (int i = 1; i <= N; i++) P[i] = P[i - 1] + E[i];

    // Query points are P_0 .. P_{N-2} (x = P_{i-1} for i = 1..N-1).
    vector<ll> xs(P.begin(), P.begin() + (N - 1));
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    LiChao lc(xs);

    vector<ll> f(N + 2, 0);  // f(N) = 0
    auto line_for = [&](int r) {
        return Line{-V[r], P[r] * V[r] - f[r]};
    };
    lc.add_line(line_for(N));
    for (int i = N - 1; i >= 1; i--) {
        f[i] = lc.query(P[i - 1]);
        if (i >= 2) lc.add_line(line_for(i));
    }

    ll ans = f[1];
    if (ans > 0) cout << "Alice " << ans << "\n";
    else if (ans < 0) cout << "Bob " << -ans << "\n";
    else cout << "Draw\n";
    return 0;
}
