#include <bits/stdc++.h>
using namespace std;

// NP1301: count occurrences of digit x in the decimal
// writings of 1..n (n <= 1e6), counting repeated digits
// within a number separately and never counting leading
// zeros. The standard per-position formula: for the digit
// at place f = 1, 10, 100, ..., with higher part H, current
// digit cur and lower part L, the count is
//   x > 0:  H * f + (cur > x ? f : cur == x ? L + 1 : 0)
//   x == 0: (H - 1) * f + (cur > 0 ? f : L + 1)   (H >= 1)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("count.in", "r", stdin)) return 0;
    if (!freopen("count.out", "w", stdout)) return 0;
    long long n;
    int x;
    if (!(cin >> n >> x)) return 0;
    long long ans = 0;
    for (long long f = 1; f <= n; f *= 10) {
        long long H = n / (f * 10);
        long long cur = (n / f) % 10;
        long long L = n % f;
        if (x == 0) {
            if (H == 0) continue;
            ans += (H - 1) * f + (cur > 0 ? f : L + 1);
        } else {
            ans += H * f + (cur > x ? f : cur == x ? L + 1 : 0);
        }
    }
    cout << ans << "\n";
    return 0;
}
