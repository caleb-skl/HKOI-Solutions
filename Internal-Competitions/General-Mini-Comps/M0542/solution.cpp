// M0542 Append
// Pair (0, x) appends the letter x.  Pair (p, r), p > 0,
// appends the r letters starting p letters back from the
// current end: s[len-p .. len-p+r-1] (hence r <= p).  A split
// of the pair sequence after pair k is a valid factorisation
// iff the suffix, decoded on its own from empty, is defined
// and reproduces the corresponding suffix of w.  Both
// properties reduce to one length condition: writing P_j for
// the total length decoded before pair j and add_j for the
// letters pair j appends, the suffix starting at k+1 is
// decodable iff p_j <= P_j - P_{k+1} for every copy pair
// j > k, i.e. P_{k+1} <= min_{j>k} (P_j - p_j).  The letters
// then match automatically, by induction on the pairs: a
// copy in the suffix reads positions whose counterparts in w
// are exactly the positions the original copy read.  Count
// the splits with a suffix minimum sweep, O(n).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> P(n + 2, 0);   // P[j] = length before pair j (1-indexed)
    vector<long long> key(n + 2, (long long)4e18); // P[j] - p_j for copy pairs
    for (int j = 1; j <= n; j++) {
        long long a;
        string b;
        cin >> a >> b;
        long long add;
        if (a == 0) {
            add = 1;
        } else {
            long long r = stoll(b);
            add = r;
            key[j] = P[j] - a;
        }
        P[j + 1] = P[j] + add;
    }
    long long sufMin = (long long)4e18;
    long long ans = 0;
    // split after pair k: suffix starts at k+1, condition P[k+1] <= min_{j>k} key[j]
    for (int k = n - 1; k >= 1; k--) {
        sufMin = min(sufMin, key[k + 1]);
        if (P[k + 1] <= sufMin) ans++;
    }
    cout << ans << "\n";
    return 0;
}
