// M1737 Halloween or Christmas?
// The judge page serves two sample variants; this implements
// the live-last, internally consistent one (see README). The
// day in OCT is written in octal, in DEC in decimal; both
// months have 31 days, and a date is valid when its WRITTEN
// two-digit day is between 01 and 31 (so DEC 27 would need
// OCT 33, whose written day 33 > 31 is invalid). OCT input
// must additionally use only octal digits.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string mon, day;
    if (!(cin >> mon >> day)) return 0;
    int written = stoi(day);
    if (mon == "OCT") {
        for (char c : day) if (c < '0' || c > '7') { cout << "No solution\n"; return 0; }
        if (written < 1 || written > 31) { cout << "No solution\n"; return 0; }
        int value = (day[0] - '0') * 8 + (day[1] - '0');
        cout << "DEC " << setw(2) << setfill('0') << value << "\n";
    } else {  // DEC
        if (written < 1 || written > 31) { cout << "No solution\n"; return 0; }
        int octWritten = (written / 8) * 10 + (written % 8);
        if (octWritten < 1 || octWritten > 31) { cout << "No solution\n"; return 0; }
        cout << "OCT " << setw(2) << setfill('0') << octWritten << "\n";
    }
    return 0;
}
