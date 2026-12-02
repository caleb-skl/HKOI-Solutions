// NP1901 - Number Game
// Read a binary string and output the number of '1' characters.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    cout << count(s.begin(), s.end(), '1') << "\n";
    return 0;
}
