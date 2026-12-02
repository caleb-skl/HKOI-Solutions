// M1221 Falling Gift Game
// Gift i falls on line i and lands at time t_i, worth p_i.  The cart
// starts on line 1 at time 0, moves right one line per second, may
// wait, and never moves left.  A set of gifts i_1 < i_2 < ... can
// all be collected iff t_{i_1} >= i_1 - 1 (the cart can be there by
// then) and t_{i_{k+1}} >= t_{i_k} + (i_{k+1} - i_k) (it can travel
// on in time).  Writing u_i = t_i - i, the travel condition is
// u_{i_k} <= u_{i_{k+1}} and the start condition is u_i >= -1.
// So: dp[i] = p_i + max{ dp[j] : j < i, u_j <= u_i } (or p_i alone
// when u_i >= -1 and no predecessor helps).  Sweep gifts in
// increasing u (ties by increasing line index) with a Fenwick tree
// for prefix maxima over line indices: when gift i is processed,
// the tree holds exactly the dp[j] with u_j < u_i (any j) or
// u_j == u_i and j < i, and the prefix query restricts to j < i.
#include <bits/stdc++.h>
using namespace std;

struct FenwickMax {
    int n;
    vector<long long> bit;
    FenwickMax(int n = 0) { init(n); }
    void init(int n_) { n = n_; bit.assign(n + 1, LLONG_MIN / 4); }
    void update(int idx, long long val) {
        for (; idx <= n; idx += idx & -idx) bit[idx] = max(bit[idx], val);
    }
    long long query(int idx) const {
        long long r = LLONG_MIN / 4;
        for (; idx > 0; idx -= idx & -idx) r = max(r, bit[idx]);
        return r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int G;
    if (!(cin >> G)) return 0;
    vector<long long> t(G + 1), p(G + 1), u(G + 1);
    for (int i = 1; i <= G; i++) {
        cin >> t[i] >> p[i];
        u[i] = t[i] - i;
    }
    vector<int> ord(G);
    iota(ord.begin(), ord.end(), 1);
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (u[a] != u[b]) return u[a] < u[b];
        return a < b;
    });
    FenwickMax fw(G);
    long long ans = 0;
    for (int i : ord) {
        long long best = fw.query(i - 1); // dp[j] for j < i, u_j <= u_i
        long long dpi;
        if (best <= LLONG_MIN / 8) {
            dpi = (u[i] >= -1) ? p[i] : LLONG_MIN / 4;
        } else {
            dpi = best + p[i];
        }
        if (dpi > LLONG_MIN / 8) {
            fw.update(i, dpi);
            ans = max(ans, dpi);
        }
    }
    cout << ans << "\n";
    return 0;
}
