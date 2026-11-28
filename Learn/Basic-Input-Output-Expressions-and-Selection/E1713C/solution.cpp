#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A, B;
    if (!(cin >> A)) return 0;
    cin >> B;
    long long s = A + B;
    if (s % 2 == 0) cout << s / 2 << "\n";
    else cout << fixed << setprecision(1) << s / 2.0 << "\n";
    return 0;
}
