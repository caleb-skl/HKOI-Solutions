#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    getline(cin, s);
    for (char& c : s) c = toupper((unsigned char)c);
    cout << s << "\n";
    return 0;
}
