// M0513 Seven
// Count positive integers <= N (N <= 777,777,777) whose
// decimal digit sum is divisible by 7: a digit DP over
// (position, sum mod 7, tight, started).  The count includes
// 0 (digit sum 0), which is subtracted at the end because
// only positive integers are counted.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    string s = to_string(N);
    long long memo[20][7][2];
    bool vis[20][7][2];
    memset(vis, 0, sizeof(vis));
    function<long long(int, int, bool, bool)> dfs = [&](int pos, int mod, bool tight, bool started) -> long long {
        if (pos == (int)s.size()) return mod == 0 ? 1 : 0; // the never-started path is 0 itself (mod stays 0)
        if (!tight && vis[pos][mod][started]) return memo[pos][mod][started];
        int lim = tight ? s[pos] - '0' : 9;
        long long res = 0;
        for (int d = 0; d <= lim; d++) {
            bool ns = started || d != 0;
            int nmod = ns ? (mod + d) % 7 : 0;
            res += dfs(pos + 1, nmod, tight && d == lim, ns);
        }
        if (!tight) {
            vis[pos][mod][started] = true;
            memo[pos][mod][started] = res;
        }
        return res;
    };
    long long withZero = dfs(0, 0, true, false);
    cout << withZero - 1 << "\n"; // exclude 0 itself
    return 0;
}
