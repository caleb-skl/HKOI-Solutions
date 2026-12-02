#include <bits/stdc++.h>
using namespace std;

// PC2521: S is a balanced sequence with one character
// deleted. If #( exceeds #) by one, the deleted character
// was a ')' and every prefix of S has balance >= 0 (prefixes
// before the deletion match the original; prefixes after
// it are one higher), so appending ')' at the end balances
// it. If #) exceeds #( by one, symmetrically every prefix
// of S has balance >= -1, so prepending '(' balances it.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    long long bal = 0;
    for (char ch : S) bal += (ch == '(' ? 1 : -1);
    if (bal > 0) cout << S << ")\n";
    else cout << "(" << S << "\n";
    return 0;
}
