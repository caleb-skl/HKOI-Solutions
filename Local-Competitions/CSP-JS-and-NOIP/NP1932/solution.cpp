#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("second.in", "r", stdin)) return 0;
    if (!freopen("second.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    long long ans;
    if (a.size() == 1) {
        ans = -1;                       // S = {0} (or empty): no second maximum
    } else if (a.size() == 2) {
        ans = a[1] % a[0];              // S = {a[0], a[1] mod a[0]}
    } else {
        long long m = a.size();
        ans = max(a[m - 3], a[m - 1] % a[m - 2]);
    }
    cout << ans << "\n";
    return 0;
}
