#include <bits/stdc++.h>
using namespace std;

// NP1812: the minimum equivalent currency system is exactly the set of
// "atoms" of the generated semigroup — denominations that cannot be
// formed from the others. Processing denominations in ascending order,
// a denomination is redundant iff it is already reachable from smaller
// ones (any representation of it uses only smaller values).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("money.in", "r", stdin)) return 0;
    if (!freopen("money.out", "w", stdout)) return 0;
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        int mx = 0;
        for (int i = 0; i < n; i++) { cin >> a[i]; mx = max(mx, a[i]); }
        sort(a.begin(), a.end());
        a.erase(unique(a.begin(), a.end()), a.end());
        vector<char> reach(mx + 1, 0);
        reach[0] = 1;
        int ans = 0;
        for (int v : a) {
            if (reach[v]) continue; // formed from smaller denominations
            ans++;
            for (int x = v; x <= mx; x++)
                if (reach[x - v]) reach[x] = 1;
        }
        cout << ans << "\n";
    }
    return 0;
}
