// M1644 Moliu Queries
// V(l, r) = number of runs in s[l..r] = 1 + #{i in [l, r-1] : s[i] != s[i+1]}.
// With t_i = [s[i] != s[i+1]], a type-2 query is
//   len(len+1)/2 + sum_{i=L}^{R-1} t_i * (i-L+1)(R-i),
// and (i-L+1)(R-i) = -i^2 + (R+L-1) i + R(1-L).
// Three Fenwick trees over t store sum t, sum t*i, sum t*i^2.
// Toggling s[L..R] flips only t_{L-1} and t_R.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

struct Fenwick {
    int n;
    vector<int64> bit;
    Fenwick(int n = 0) { init(n); }
    void init(int n_) { n = n_; bit.assign(n + 1, 0); }
    void add(int idx, int64 delta) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += delta;
    }
    int64 sumPrefix(int idx) const {
        int64 s = 0;
        for (; idx > 0; idx -= idx & -idx) s += bit[idx];
        return s;
    }
    int64 rangeSum(int l, int r) const {
        if (l > r) return 0;
        return sumPrefix(r) - sumPrefix(l - 1);
    }
};

static string toString(__int128 x) {
    if (x == 0) return "0";
    bool neg = x < 0;
    if (neg) x = -x;
    string s;
    while (x > 0) {
        s.push_back(char('0' + (int)(x % 10)));
        x /= 10;
    }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string str;
    cin >> str;
    vector<int> s(N + 2, 0);
    for (int i = 1; i <= N; i++) s[i] = (str[i - 1] == '1');
    vector<int> t(N + 2, 0); // t[i] for i in 1..N-1
    Fenwick f0(N + 2), f1(N + 2), f2(N + 2);
    auto setT = [&](int i, int val) {
        if (i < 1 || i > N - 1) return;
        int delta = val - t[i];
        if (delta == 0) return;
        t[i] = val;
        f0.add(i, delta);
        f1.add(i, (int64)delta * i);
        f2.add(i, (int64)delta * i * i);
    };
    for (int i = 1; i < N; i++) setT(i, s[i] != s[i + 1] ? 1 : 0);
    int Q;
    cin >> Q;
    string out;
    for (int q = 0; q < Q; q++) {
        int type, L, R;
        cin >> type >> L >> R;
        if (type == 1) {
            if (L > 1) setT(L - 1, t[L - 1] ^ 1);
            if (R < N) setT(R, t[R] ^ 1);
        } else {
            int64 len = R - L + 1;
            __int128 ans = (__int128)len * (len + 1) / 2;
            if (L < R) {
                __int128 S0 = f0.rangeSum(L, R - 1);
                __int128 S1 = f1.rangeSum(L, R - 1);
                __int128 S2 = f2.rangeSum(L, R - 1);
                ans += -S2 + (__int128)(R + L - 1) * S1 + (__int128)R * (1 - L) * S0;
            }
            out += toString(ans);
            out += '\n';
        }
    }
    cout << out;
    return 0;
}
