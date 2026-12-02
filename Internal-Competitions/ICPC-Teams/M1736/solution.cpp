// M1736 Palindromic Subsequences
// Count palindromic subsequences by index set, split by
// parity of length, modulo 1e9+7. For interval [l, r] let
// A = (odd, even). Palindromic sets not using both ends are
// counted by inclusion-exclusion:
//   A[l+1][r] + A[l][r-1] - A[l+1][r-1].
// If S[l] == S[r], the sets using both ends are {l} + P + {r}
// for P any palindromic set inside (or empty); adding two
// characters preserves parity and the empty P adds one even
// set, contributing (odd', even' + 1) where (odd', even') =
// A[l+1][r-1] — which cancels the subtraction, giving
// A[l][r] = A[l+1][r] + A[l][r-1] + (0, 1) componentwise.
// O(n^2) time, O(n) memory over interval lengths.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int n = (int)S.size();
    if (n == 1) { cout << "1 0\n"; return 0; }
    vector<int> o2(n, 0), e2(n, 0);          // length len-2 (empty intervals: 0)
    vector<int> o1(n, 0), e1(n, 0);          // length len-1; start with length 1
    vector<int> oc(n, 0), ec(n, 0);
    for (int i = 0; i < n; i++) o1[i] = 1;   // singletons
    for (int len = 2; len <= n; len++) {
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1;
            long long o, e;
            if (S[l] == S[r]) {
                o = (long long)o1[l + 1] + o1[l];
                e = (long long)e1[l + 1] + e1[l] + 1;
            } else {
                o = (long long)o1[l + 1] + o1[l] - o2[l + 1];
                e = (long long)e1[l + 1] + e1[l] - e2[l + 1];
            }
            oc[l] = int((o % MOD + MOD) % MOD);
            ec[l] = int((e % MOD + MOD) % MOD);
        }
        o2 = o1; e2 = e1;
        o1 = oc; e1 = ec;
    }
    cout << o1[0] << ' ' << e1[0] << "\n";
    return 0;
}
