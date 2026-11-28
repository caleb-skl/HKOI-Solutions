#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int X, L, R;
    if (!(cin >> X)) return 0;
    cin >> L >> R;
    cout << boolalpha << (L <= X && X <= R) << "\n";
    return 0;
}
