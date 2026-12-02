#include <bits/stdc++.h>
using namespace std;

// PC2311: count monodigit (repdigit) integers in [1, N]:
// for each length and each digit d = 1..9 the repdigit
// d * (111...1) is the only candidate.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    long long ans = 0;
    long long rep = 0;
    for (int len = 1; len <= 10; len++) {
        rep = rep * 10 + 1;
        for (int d = 1; d <= 9; d++)
            if (rep * d <= N) ans++;
    }
    cout << ans << "\n";
    return 0;
}
