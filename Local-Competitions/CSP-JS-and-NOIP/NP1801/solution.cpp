#include <bits/stdc++.h>
using namespace std;

int main() {
    if (!freopen("title.in", "r", stdin)) return 0;
    if (!freopen("title.out", "w", stdout)) return 0;
    long long ans = 0;
    char c;
    while (cin >> noskipws >> c) {
        if (c != ' ' && c != '\n' && c != '\r') ans++;
    }
    cout << ans << "\n";
    return 0;
}
