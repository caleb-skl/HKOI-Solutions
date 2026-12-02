// M0921 Range Maximum Query
// Static range maximum queries (1-based, inclusive).  n can be
// 1,000,000 but there are at most 10,000 queries and the memory
// limit is 32 MB (too small for a sparse table), so an iterative
// segment tree (2n ints) answers each query in O(log n).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    int SZ = 1;
    while (SZ < n) SZ <<= 1;
    vector<int> t(2 * SZ, INT_MIN);
    for (int i = 0; i < n; i++) cin >> t[SZ + i];
    for (int i = SZ - 1; i >= 1; i--) t[i] = max(t[2 * i], t[2 * i + 1]);
    string out;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        if (a > b) swap(a, b);
        int l = SZ + a, r = SZ + b, ans = INT_MIN;
        while (l <= r) {
            if (l % 2 == 1) ans = max(ans, t[l++]);
            if (r % 2 == 0) ans = max(ans, t[r--]);
            l /= 2; r /= 2;
        }
        out += to_string(ans);
        out += '\n';
    }
    cout << out;
    return 0;
}
