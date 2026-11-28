#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, sepline;
    getline(cin, s);
    getline(cin, sepline);
    char sep = sepline.empty() ? ' ' : sepline[0];
    string cur;
    for (char c : s) {
        if (c == sep) {
            cout << cur << "\n";
            cur.clear();
        } else {
            cur += c;
        }
    }
    cout << cur << "\n";
    return 0;
}
