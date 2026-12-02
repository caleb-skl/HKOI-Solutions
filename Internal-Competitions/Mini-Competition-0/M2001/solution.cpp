// M2001 Corona and WFH
// Add 14 days to a 2020 date (leap year: February has 29
// days).  Wrap past December into January.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string mon;
    int d;
    if (!(cin >> mon >> d)) return 0;
    vector<string> names = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN",
                            "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
    vector<int> len = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int m = (int)(find(names.begin(), names.end(), mon) - names.begin());
    d += 14;
    while (d > len[m]) {
        d -= len[m];
        m = (m + 1) % 12;
    }
    cout << names[m] << ' ' << d << "\n";
    return 0;
}
