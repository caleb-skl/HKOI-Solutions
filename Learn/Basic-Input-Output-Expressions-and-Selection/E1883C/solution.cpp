#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double X;
    if (!(cin >> X)) return 0;
    cout << (long long)round(X) << "\n" << (long long)trunc(X) << "\n" << (long long)floor(X) << "\n" << (long long)ceil(X) << "\n";
    return 0;
}
