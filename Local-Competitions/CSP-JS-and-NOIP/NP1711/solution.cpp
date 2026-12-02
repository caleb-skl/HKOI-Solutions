#include <bits/stdc++.h>
using namespace std;

// NP1711: largest value not expressible as a*x + b*y (x, y >= 0)
// for coprime a, b is a*b - a - b (Frobenius).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("math.in", "r", stdin)) return 0;
    freopen("math.out", "w", stdout);
    long long a, b;
    if (!(cin >> a >> b)) return 0;
    cout << a * b - a - b << "\n";
    return 0;
}
