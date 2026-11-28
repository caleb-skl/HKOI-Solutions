#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A, B;
    if (!(cin >> A)) return 0;
    cin >> B;
    cout << boolalpha << (not (A == B)) << "\n";
    return 0;
}
