// M1835 Clock Angle
// Continuous hands: hour hand at ((hh mod 12) + mm/60 +
// ss/3600) * 30 degrees, minute hand at (mm + ss/60) * 6
// degrees; output the smaller angle between them.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    int hh = stoi(s.substr(0, 2));
    int mm = stoi(s.substr(3, 2));
    int ss = stoi(s.substr(6, 2));
    double hour = ((hh % 12) + mm / 60.0 + ss / 3600.0) * 30.0;
    double minute = (mm + ss / 60.0) * 6.0;
    double d = fabs(hour - minute);
    d = min(d, 360.0 - d);
    cout.setf(ios::fixed);
    cout << setprecision(10) << d + 1e-12 << "\n";
    return 0;
}
