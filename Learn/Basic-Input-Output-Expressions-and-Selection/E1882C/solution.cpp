#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    long long c = llround(sqrt((long double)N));
    bool ok = false;
    for (long long k = c - 1; k <= c + 1; ++k) {
        if (k >= 0 && k * k == N) ok = true;
    }
    cout << (ok ? "Square" : "Not square") << "\n";
    return 0;
}
