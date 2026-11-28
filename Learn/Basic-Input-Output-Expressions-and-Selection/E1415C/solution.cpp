#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int S, A;
    if (!(cin >> S)) return 0;
    cin >> A;
    cout << ((S >= 50 && A <= 5) ? "Pass" : "Fail") << "\n";
    return 0;
}
