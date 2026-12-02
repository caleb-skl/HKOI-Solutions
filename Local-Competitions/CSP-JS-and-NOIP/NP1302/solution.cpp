#include <bits/stdc++.h>
using namespace std;

// NP1302: evaluate a +/* expression (no brackets, normal
// precedence). If the exact value has more than 4 digits,
// print only its last 4 digits with leading zeros dropped
// (i.e. print value mod 10000 as a plain integer); otherwise
// print the value. Two tracks: the value modulo 10000 with
// ordinary modular arithmetic, and a saturated value capped
// at 10000 ("10000" means ">= 10000") that decides which
// printing rule applies. All operands are non-negative, so
// saturation is sound; a saturated factor times an exact 0
// is still 0.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("expr.in", "r", stdin)) return 0;
    if (!freopen("expr.out", "w", stdout)) return 0;
    string s;
    if (!getline(cin, s)) return 0;
    const long long CAP = 10000;
    long long termMod = 0;   // current product term, mod 10000
    long long termSat = 0;   // current product term, saturated
    long long totMod = 0;    // sum of finished terms, mod 10000
    long long totSat = 0;    // sum of finished terms, saturated
    size_t i = 0;
    auto readNum = [&]() -> long long {
        long long v = 0;
        while (i < s.size() && isdigit((unsigned char)s[i])) {
            v = v * 10 + (s[i] - '0');
            i++;
        }
        return v;
    };
    long long first = readNum();
    termMod = first % 10000;
    termSat = min(first, CAP);
    while (i < s.size()) {
        char op = s[i++];
        long long v = readNum();
        if (op == '*') {
            termMod = termMod * (v % 10000) % 10000;
            if (v == 0 || termSat == 0) termSat = 0;
            else if (termSat >= CAP || v >= CAP || termSat * v >= CAP) termSat = CAP;
            else termSat = termSat * v;
        } else {  // '+'
            totMod = (totMod + termMod) % 10000;
            totSat = min(CAP, totSat + termSat);
            termMod = v % 10000;
            termSat = min(v, CAP);
        }
    }
    totMod = (totMod + termMod) % 10000;
    totSat = min(CAP, totSat + termSat);
    if (totSat < CAP) {
        cout << totSat << "\n";  // saturated value is exact here
    } else {
        cout << totMod << "\n";  // last 4 digits, leading zeros dropped
    }
    return 0;
}
