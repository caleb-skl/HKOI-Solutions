#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long T;
    if (!(cin >> T)) return 0;
    cout << (T <= 0 ? "Freezing" : "Above freezing") << "\n";
    return 0;
}
