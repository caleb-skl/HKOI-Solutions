#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int X, L, R;
    if (!(cin >> X)) return 0;
    cin >> L >> R;
    cout << ((X < L || X > R) ? "Warning" : "Safe") << "\n";
    return 0;
}
