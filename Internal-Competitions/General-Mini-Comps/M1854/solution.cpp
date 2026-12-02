// M1854 Photocards (file I/O: photocards.in / photocards.out)
// A subsegment has equal counts of all M kinds iff the prefix-count
// difference vectors D[i] = (pref[i][c] - pref[i][0])_{c>=1} at its two
// ends agree.  Instead of materialising D, keep the 64-bit rolling
// hash H[i] = sum_c pref[i][c] * R_c (fixed random odd R_c, arithmetic
// mod 2^64): H updates in O(1) per character, and equal D implies
// equal H (a collision needs two different count vectors with the
// same hash, probability ~ N^2 / 2^65).  Count equal-H pairs by
// sorting.  (The task page's opening sentence describes a different
// coupon-collector task; the counting task and both samples are what
// is implemented here.)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("photocards.in", "r", stdin)) return 0;
    if (!freopen("photocards.out", "w", stdout)) return 0;
    int N, M;
    if (!(cin >> N >> M)) return 0;
    string s;
    cin >> s;
    uint64_t R[26];
    uint64_t seed = 0x9E3779B97F4A7C15ULL;
    for (int c = 0; c < 26; c++) { // splitmix64
        seed += 0x9E3779B97F4A7C15ULL;
        uint64_t z = seed;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        R[c] = (z ^ (z >> 31)) | 1ULL;
    }
    // Invariance: shifting every count by the same amount must not
    // change H, so R[0] = -(R[1] + ... + R[M-1]).
    uint64_t sum = 0;
    for (int c = 1; c < M; c++) sum += R[c];
    R[0] = 0 - sum;
    vector<uint64_t> H;
    H.reserve(N + 1);
    uint64_t cur = 0;
    H.push_back(cur);
    for (int i = 0; i < N; i++) {
        cur += R[s[i] - 'a'];
        H.push_back(cur);
    }
    sort(H.begin(), H.end());
    long long ans = 0;
    for (size_t i = 0; i < H.size(); ) {
        size_t j = i;
        while (j < H.size() && H[j] == H[i]) j++;
        long long cnt = (long long)(j - i);
        ans += cnt * (cnt - 1) / 2;
        i = j;
    }
    cout << ans << "\n";
    return 0;
}
