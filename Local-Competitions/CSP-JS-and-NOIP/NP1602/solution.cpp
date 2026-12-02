#include <bits/stdc++.h>
using namespace std;

// NP1602: a palindromic YYYYMMDD date is determined by its
// year: MMDD must be the reverse of the year's digits.
// Enumerate all years 1000..9999, keep the valid calendar
// dates, and count those inside the given range.

bool leap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("date.in", "r", stdin)) return 0;
    if (!freopen("date.out", "w", stdout)) return 0;
    long long d1, d2;
    if (!(cin >> d1)) return 0;
    cin >> d2;
    static const int mdays[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int ans = 0;
    for (int y = 1000; y <= 9999; y++) {
        int rev = (y % 10) * 1000 + ((y / 10) % 10) * 100 + ((y / 100) % 10) * 10 + (y / 1000);
        int mm = rev / 100, dd = rev % 100;
        if (mm < 1 || mm > 12) continue;
        int lim = mdays[mm] + (mm == 2 && leap(y) ? 1 : 0);
        if (dd < 1 || dd > lim) continue;
        long long full = (long long)y * 10000 + rev;
        if (full >= d1 && full <= d2) ans++;
    }
    cout << ans << "\n";
    return 0;
}
