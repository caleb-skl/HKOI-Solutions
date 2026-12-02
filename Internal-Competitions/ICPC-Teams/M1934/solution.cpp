// M1934 Offline Ranking
// Rank of K among [1..N] in lexicographic (string) order, where
// N and K can have a million digits. rank = 1 + #{x <= N :
// str(x) < str(K)}. Numbers lexicographically below K split by
// their first difference position i: they share K's prefix of
// length i, have a smaller digit d there, then anything. For a
// prefix P of length l, the count of x <= N starting with P is
// one of three values depending on P vs the length-l prefix of
// N: R_{L-l+1} if P < Npref, R_{L-l} + Nsuf + 1 if P = Npref,
// R_{L-l} if P > Npref, where R_m = 111...1 (m ones) and L =
// len(N). The prefix comparison K vs N is decided by their
// first differing digit, so each position contributes a
// multiple of one or two repunits; repunit sums are evaluated
// by suffix sums over digit positions, giving an O(L) algorithm.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string Ns, Ks;
    if (!(cin >> Ns >> Ks)) return 0;
    int L = (int)Ns.size(), lk = (int)Ks.size();
    // First index where K and N differ (within K's length).
    int jstar = -1, sign = 0;
    for (int i = 0; i < lk; i++) {
        if (Ks[i] != Ns[i]) { jstar = i; sign = (Ks[i] < Ns[i]) ? -1 : 1; break; }
    }
    vector<long long> gamma(L + 2, 0);  // gamma[m] = coefficient of R_m
    int eqPos = -1;                     // position of the P == Npref case, if any
    for (int i = 0; i < lk; i++) {
        int kd = Ks[i] - '0';
        int lo = (i == 0) ? 1 : 0;
        int cnt = kd - lo;
        if (cnt <= 0) continue;
        int a = (jstar == -1 || i <= jstar) ? 0 : sign;  // cmp of length-i prefixes
        if (a < 0) {
            gamma[L - i] += cnt;
        } else if (a > 0) {
            gamma[L - i - 1] += cnt;
        } else {
            int nd = Ns[i] - '0';
            int dLow = max(0, min(kd, nd) - lo);
            int dEq = (lo <= nd && nd < kd) ? 1 : 0;
            int dHigh = cnt - dLow - dEq;
            gamma[L - i] += dLow;
            gamma[L - i - 1] += dHigh + dEq;
            if (dEq) eqPos = i;
        }
    }
    // dig[p] = suffix sum of gamma above p (digits before carrying).
    vector<long long> dig(L + 3, 0);
    long long suf = 0;
    for (int p = L; p >= 0; p--) {
        dig[p] = suf;
        suf += gamma[p];
    }
    dig[0] += (lk - 1);  // proper prefixes of K
    if (eqPos >= 0) {
        // Add Nsuf + 1, where Nsuf = digits of N after eqPos.
        for (int k = 0; eqPos + 1 + k < L; k++) {
            int digit = Ns[L - 1 - k] - '0';
            dig[k] += digit;
        }
        dig[0] += 1;
    }
    dig[0] += 1;  // rank = smaller count + 1
    for (int p = 0; p + 1 < (int)dig.size(); p++) {
        dig[p + 1] += dig[p] / 10;
        dig[p] %= 10;
    }
    int top = (int)dig.size() - 1;
    while (top > 0 && dig[top] == 0) top--;
    string out;
    for (int p = top; p >= 0; p--) out.push_back(char('0' + dig[p]));
    cout << out << "\n";
    return 0;
}
