#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double x;
    if (!(cin >> x)) return 0;
    long long r1 = (long long)floor(x + 0.5);
    long long r2 = (long long)(x >= 0 ? floor(x + 0.5) : ceil(x - 0.5));
    cout << r1 << "\n" << r2 << "\n";
    return 0;
}
