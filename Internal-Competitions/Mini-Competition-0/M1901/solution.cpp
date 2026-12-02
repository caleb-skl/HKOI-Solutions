// M1901 Zero and Heart Model
// Area = triangle ABD (base x, height y) plus two
// semicircles of radius x/4: xy/2 + pi x^2 / 16.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double x, y;
    if (!(cin >> x >> y)) return 0;
    const double PI = acos(-1.0);
    double ans = x * y / 2 + PI * x * x / 16;
    cout << fixed << setprecision(10) << ans << "\n";
    return 0;
}
