// M1011 Benford's Law
// The input is one line of text.  An "integer" in it is a token
// delimited by spaces (or the ends of the line) consisting entirely
// of digits -- digits embedded in a word, like the 2010 in
// "HKOI2010", do not count, and neither do digit strings attached
// to punctuation.  Count DISTINCT integer values (each value once,
// however often it recurs) grouped by their first digit, and
// output one line "d count" per first digit that occurs, in
// increasing digit order.  Integers fit in a signed 32-bit int and
// have no leading zeros, so the first digit of the token is the
// first digit of the value.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    getline(cin, line);
    long long cnt[10] = {0};
    set<long long> seen;
    size_t i = 0, n = line.size();
    while (i < n) {
        while (i < n && line[i] == ' ') i++;
        size_t j = i;
        while (j < n && line[j] != ' ') j++;
        if (j > i) {
            string tok = line.substr(i, j - i);
            bool allDigits = all_of(tok.begin(), tok.end(), [](char ch) { return isdigit((unsigned char)ch); });
            if (allDigits) {
                long long val = stoll(tok);
                if (seen.insert(val).second) cnt[tok[0] - '0']++;
            }
        }
        i = j;
    }
    for (int d = 0; d <= 9; d++) {
        if (cnt[d] > 0) cout << d << ' ' << cnt[d] << "\n";
    }
    return 0;
}
