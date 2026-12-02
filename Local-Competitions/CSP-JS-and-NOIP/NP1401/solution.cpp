#include <bits/stdc++.h>
using namespace std;

// NP1401: an element is "good" if it equals the sum of two
// elements at two other, distinct positions (so a single 1
// cannot make 2 good via 1 + 1). Count the good positions.
// n <= 100, so a direct O(n^3) check is fine.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("count.in", "r", stdin)) return 0;
    if (!freopen("count.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    int ans = 0;
    for (int k = 0; k < n; k++) {
        bool good = false;
        for (int i = 0; i < n && !good; i++) {
            if (i == k) continue;
            for (int j = i + 1; j < n; j++) {
                if (j == k) continue;
                if (a[i] + a[j] == a[k]) { good = true; break; }
            }
        }
        if (good) ans++;
    }
    cout << ans << "\n";
    return 0;
}
