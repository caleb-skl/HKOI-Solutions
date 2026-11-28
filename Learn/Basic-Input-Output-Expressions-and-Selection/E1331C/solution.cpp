#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int X;
    if (!(cin >> X)) return 0;
    cout << ((0 <= X && X <= 10) ? "Within" : "Outside") << "\n";
    return 0;
}
