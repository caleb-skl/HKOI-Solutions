#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// PC2214: number of distinct length-4 subsequences of S.
// f[l] = number of distinct subsequences of length l in
// the processed prefix. When character c is processed,
// the new length-l subsequences it creates equal
// f[l-1] minus the value f[l-1] had at the previous
// occurrence of c (those were already created then);
// snap[l][c] stores that snapshot. Lengths are updated
// descending so f[l-1] is still the pre-character value.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    ll f[5] = {1, 0, 0, 0, 0};  // f[0] = 1 (empty subsequence)
    ll snap[5][26] = {};
    for (char ch : S) {
        int c = ch - 'a';
        for (int l = 4; l >= 1; l--) {
            ll delta = f[l - 1] - snap[l][c];
            f[l] += delta;
            snap[l][c] = f[l - 1];
        }
    }
    cout << f[4] << "\n";
    return 0;
}
