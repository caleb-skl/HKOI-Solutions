#include <bits/stdc++.h>
using namespace std;

// NP1303: characteristic_i is the maximum subarray sum over
// a_1..a_i (Kadane running maximum). score_1 = char_1, and
// score_i = max_{j < i} (score_j + char_j) for i >= 2, so
// with T_i = max_{j <= i} (score_j + char_j) each new score
// is just the previous T. Scores can reach about 1e21 in
// magnitude (n up to 1e6, |char| up to 1e15), beyond int64,
// so T and the scores are kept in __int128; characteristics
// fit in int64. The answer is max(char_1, T_{n-1}), printed
// with its sign and its absolute value modulo p.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("number.in", "r", stdin)) return 0;
    if (!freopen("number.out", "w", stdout)) return 0;
    int n;
    long long p;
    if (!(cin >> n >> p)) return 0;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    long long endMax = a[0];   // max subarray sum ending at i
    long long ch = a[0];       // characteristic_i
    __int128 T = (__int128)2 * ch;  // T_1 = score_1 + char_1
    __int128 best = ch;             // max score so far (score_1)
    for (int i = 1; i < n; i++) {
        endMax = max(a[i], endMax + a[i]);
        ch = max(ch, endMax);
        __int128 score = T;         // score_{i+1} = T_i
        if (score > best) best = score;
        __int128 cand = score + ch; // t_{i+1}
        if (cand > T) T = cand;
    }
    long long mod = (long long)(best >= 0 ? best % p : (-best) % p);
    if (best < 0) cout << '-';
    cout << mod << "\n";
    return 0;
}
