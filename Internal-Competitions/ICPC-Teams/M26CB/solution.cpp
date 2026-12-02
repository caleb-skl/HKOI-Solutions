// M26CB Brainrot
// Smallest rearrangement of the digits of N (read as a
// string; up to ~25921 digits) with no leading zero and
// no substring "67".  Greedy left to right: place the
// smallest available digit that is legal (nonzero first;
// not '7' right after a '6') and leaves the remainder
// arrangeable.  The remainder after placing digit d is
// always arrangeable when d != '6' (descending order has
// no "67" and the junction is safe).  After a '6' it is
// arrangeable iff the remainder has no '7', or has some
// digit outside {6,7} to step onto next; a remainder made
// only of 6s and 7s with a 7 present forces a "67".
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    long long cnt[10] = {};
    for (char ch : s) cnt[ch - '0']++;
    string out;
    out.reserve(s.size());
    for (size_t pos = 0; pos < s.size(); pos++) {
        for (int d = 0; d <= 9; d++) {
            if (cnt[d] == 0) continue;
            if (pos == 0 && d == 0) continue;
            if (!out.empty() && out.back() == '6' && d == 7) continue;
            cnt[d]--;
            // feasibility after placing a '6': bad iff some '7'
            // remains but no digit outside {6,7} remains
            bool bad = false;
            if (d == 6 && cnt[7] > 0) {
                long long others = 0;
                for (int e = 0; e <= 9; e++)
                    if (e != 6 && e != 7) others += cnt[e];
                bad = (others == 0);
            }
            if (!bad) { out.push_back(char('0' + d)); break; }
            cnt[d]++;
        }
    }
    cout << out << "\n";
    return 0;
}
