// M1601 Valentine Day of Week
// 14 Feb 2016 was a Sunday (Sample 1).  The shift to year
// Y accumulates 365 + isLeap(y) for each year crossed;
// leap years follow the Gregorian rule stated in the
// task (divisible by 400, or by 4 but not by 100).
#include <bits/stdc++.h>
using namespace std;

bool leap(long long y) {
    return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long Y;
    if (!(cin >> Y)) return 0;
    long long off = 0;
    if (Y >= 2016) {
        for (long long y = 2016; y < Y; y++) off += 365 + (leap(y) ? 1 : 0);
    } else {
        for (long long y = Y; y < 2016; y++) off -= 365 + (leap(y) ? 1 : 0);
    }
    int w = (int)((off % 7 + 7) % 7); // 0 = Sunday
    const char* names[7] = {"Sunday", "Monday", "Tuesday", "Wednesday",
                            "Thursday", "Friday", "Saturday"};
    cout << names[w] << "\n";
    return 0;
}
