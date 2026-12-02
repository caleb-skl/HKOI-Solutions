#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("date.in", "r", stdin)) return 0;
    if (!freopen("date.out", "w", stdout)) return 0;
    string s;
    if (!(cin >> s)) return 0;
    const int dim[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int ans = 4;
    for (int m = 1; m <= 12; m++) {
        for (int d = 1; d <= dim[m]; d++) {
            char buf[6];
            snprintf(buf, sizeof buf, "%02d-%02d", m, d);
            int cost = 0;
            for (int i = 0; i < 5; i++)
                if (buf[i] != s[i]) cost++;
            ans = min(ans, cost);
        }
    }
    cout << ans << "\n";
    return 0;
}
