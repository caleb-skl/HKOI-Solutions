#include <bits/stdc++.h>
using namespace std;

// PC2411: count palindromes in [L, R] as F(R) - F(L - 1),
// where F(x) counts palindromes <= x. Palindromes of a
// given length d are determined by their first ceil(d/2)
// digits (the "prefix", which cannot start with 0): there
// are 9 * 10^(ceil(d/2) - 1) of each length. For x's own
// length, take x's prefix p: every smaller prefix gives a
// palindrome below x, and p's own mirrored palindrome
// counts iff it does not exceed x.

static long long mirrorPal(long long prefix, int len) {
    long long result = prefix;
    long long t = (len % 2 == 1) ? prefix / 10 : prefix;
    while (t > 0) {
        result = result * 10 + (t % 10);
        t /= 10;
    }
    return result;
}

static long long F(long long x) {
    if (x <= 0) return 0;
    string s = to_string(x);
    int len = (int)s.size();
    long long total = 0;
    long long pow10 = 1;
    for (int d = 1; d < len; d++) {
        int half = (d + 1) / 2;
        long long p = 1;
        for (int i = 1; i < half; i++) p *= 10;
        total += 9 * p;
    }
    int half = (len + 1) / 2;
    long long prefix = stoll(s.substr(0, half));
    long long smallest = 1;
    for (int i = 1; i < half; i++) smallest *= 10;
    total += (prefix - smallest);
    if (mirrorPal(prefix, len) <= x) total += 1;
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long L, R;
    if (!(cin >> L >> R)) return 0;
    cout << F(R) - F(L - 1) << "\n";
    return 0;
}
