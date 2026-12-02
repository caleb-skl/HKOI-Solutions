#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

// PC2213: use every digit of N exactly once to form two
// non-empty integers minimising their sum. A number may
// consist entirely of zeros (value 0, per the statement's
// 1000 -> 1 + 000 example); otherwise it may not have a
// leading zero.
// Case (i): one number is all zeros. Then the other
// holds all the non-zero digits (extra zeros only make
// it longer), arranged ascending: sum = that number.
// Case (ii): both numbers have a non-zero leading digit.
// For a fixed length split, the leading digits are the
// only constrained places: try every feasible ordered
// pair of leading digits, and pair the remaining digits
// largest-digit with smallest-place (rearrangement
// inequality). All length splits are tried.

string toString(i128 x) {
    if (x == 0) return "0";
    string s;
    while (x > 0) {
        s.push_back('0' + (int)(x % 10));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string ns;
    if (!(cin >> ns)) return 0;
    vector<int> cnt(10, 0);
    for (char c : ns) cnt[c - '0']++;
    int L = (int)ns.size();
    int zeros = cnt[0];
    int nonzero = L - zeros;
    vector<int> digits;  // ascending
    for (int d = 0; d <= 9; d++)
        for (int i = 0; i < cnt[d]; i++) digits.push_back(d);

    const i128 INF = (i128)1 << 120;
    i128 best = INF;

    // powers of 10
    i128 pow10[25];
    pow10[0] = 1;
    for (int i = 1; i < 25; i++) pow10[i] = pow10[i - 1] * 10;

    // Case (i): one number all zeros (needs zeros >= 1)
    if (zeros >= 1 && nonzero >= 1) {
        i128 v = 0;
        for (int d = 1; d <= 9; d++)
            for (int i = 0; i < cnt[d]; i++) v = v * 10 + d;
        best = min(best, v);
    }
    // Case (ii): both numbers have a non-zero leading digit
    if (nonzero >= 2) {
        for (int l1 = 1; l1 <= L - 1; l1++) {
            int l2 = L - l1;
            // coefficient exponents: side A 0..l1-1, side B 0..l2-1
            vector<int> exps;
            for (int e = 0; e < l1; e++) exps.push_back(e);
            for (int e = 0; e < l2; e++) exps.push_back(e);
            int leadA = l1 - 1, leadB = l2 - 1;
            // remaining exponents after removing both leading slots
            vector<int> rest = exps;
            rest.erase(find(rest.begin(), rest.end(), leadA));
            rest.erase(find(rest.begin(), rest.end(), leadB));
            sort(rest.begin(), rest.end());  // ascending places
            for (int x = 1; x <= 9; x++) {
                if (cnt[x] == 0) continue;
                for (int y = 1; y <= 9; y++) {
                    if (cnt[y] - (y == x ? 1 : 0) <= 0) continue;
                    vector<int> rem = digits;
                    rem.erase(find(rem.begin(), rem.end(), x));
                    rem.erase(find(rem.begin(), rem.end(), y));
                    sort(rem.begin(), rem.end(), greater<int>());
                    i128 sum = (i128)x * pow10[leadA] + (i128)y * pow10[leadB];
                    for (size_t i = 0; i < rem.size(); i++)
                        sum += (i128)rem[i] * pow10[rest[i]];
                    best = min(best, sum);
                }
            }
        }
    }
    cout << toString(best) << "\n";
    return 0;
}
