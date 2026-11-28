#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A, B, C;
    if (!(cin >> A)) return 0;
    cin >> B >> C;
    bool result = (A && B) || (!C);
    cout << boolalpha << result << "\n";
    return 0;
}
