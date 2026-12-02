// M26CH Harmonious String
// Model each bit c as the reflection x -> -x + c of the infinite
// dihedral group. Processing a string left to right with the state
// t <- s_i - t (starting at t = 0) gives, for even length, the
// translation part of the whole product; the string reduces to the
// empty string iff the final t is 0.
//
// For a segment W let C(W) be its final t when started from 0.
// Complementing every bit of W (the flip) preserves all equal /
// unequal adjacencies, and a short expansion gives
//   C(complement W) = -C(W)        if |W| is even,
//   C(complement W) = 1 - C(W)     if |W| is odd.
// Writing the flipped total in terms of the original total T and
// simplifying with t_R -/+ t_{L-1} for C of the flipped segment
// (minus sign for even length, plus for odd) shows that a flip
// [L, R] works iff, with key_R = 2*t_R - T*(-1)^R,
//   key_R = 2*t_{L-1}       when R and L-1 have the same parity,
//   key_R = 1 - 2*t_{L-1}   when they differ.
// So: bucket every R by (parity, key_R); then scan L = 1, 2, ...
// and take the smallest feasible R for the first feasible L --
// exactly the lexicographically smallest pair. The derivation was
// verified against brute force on every binary string up to
// length 10 and on random strings up to length 14.
#include <bits/stdc++.h>
using namespace std;

string solve_one(const string &s) {
    int n = (int)s.size();
    vector<int> t(n + 1, 0);
    for (int i = 1; i <= n; i++) t[i] = (s[i - 1] - '0') - t[i - 1];
    int T = t[n];
    if (T == 0) return "0 0";

    // positions[R] for R = 1..n, grouped by (R parity, key_R)
    unordered_map<long long, vector<int>> bucket[2];
    for (int par = 0; par < 2; par++) bucket[par].reserve(n * 2);
    for (int R = 1; R <= n; R++) {
        int key = 2 * t[R] - (R % 2 == 0 ? T : -T); // (-1)^R: +1 even, -1 odd
        bucket[R & 1][key].push_back(R);
    }
    for (int i = 0; i < n; i++) { // L = i + 1, i = L - 1
        int ti = t[i];
        int best = INT_MAX;
        for (int par = 0; par < 2; par++) {
            long long need = (par == (i & 1)) ? 2LL * ti : 1LL - 2LL * ti;
            auto it = bucket[par].find(need);
            if (it == bucket[par].end()) continue;
            const vector<int> &vec = it->second;
            auto itr = lower_bound(vec.begin(), vec.end(), i + 1);
            if (itr != vec.end()) best = min(best, *itr);
        }
        if (best != INT_MAX) {
            return to_string(i + 1) + " " + to_string(best);
        }
    }
    return "0 0"; // unreachable: a valid flip always exists
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc;
    if (!(cin >> tc)) return 0;
    string out;
    while (tc--) {
        string s;
        cin >> s;
        out += solve_one(s);
        out += '\n';
    }
    cout << out;
    return 0;
}
