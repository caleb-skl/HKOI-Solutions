// M1754 Address Shortening
// Rewrite N addresses (dimension M, coordinates in [0, 1000])
// into a common smaller dimension L' <= L, preserving all
// pairwise Manhattan distances exactly; new coordinates may be
// any integers in [0, 1e9].  N is 7 or 11 in the subtasks.
// Method: cut decomposition.  For one original coordinate with
// values v_i, |v_i - v_j| = sum over gaps g between consecutive
// distinct values of g * [the cut {i : v_i > t} separates i, j].
// Accumulating these weights over all coordinates and over
// canonical cut masks (bit 0 fixed to 0 by complementing) gives
// at most 2^(N-1) - 1 distinct cuts (1023 for N = 11 <= L = 1050;
// 63 for N = 7 <= L = 2550).  Each distinct cut becomes one new
// coordinate: W[mask] for landmarks inside the cut, else 0.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, L;
    if (!(cin >> N >> M >> L)) return 0;
    vector<vector<int>> a(N, vector<int>(M));
    for (int i = 0; i < N; i++)
        for (int k = 0; k < M; k++) cin >> a[i][k];
    int SZ = 1 << N;
    vector<long long> W(SZ, 0);
    vector<int> vals(N);
    for (int k = 0; k < M; k++) {
        for (int i = 0; i < N; i++) vals[i] = a[i][k];
        vector<int> distinct = vals;
        sort(distinct.begin(), distinct.end());
        distinct.erase(unique(distinct.begin(), distinct.end()), distinct.end());
        for (size_t t = 0; t + 1 < distinct.size(); t++) {
            long long gap = (long long)distinct[t + 1] - distinct[t];
            int mask = 0;
            for (int i = 0; i < N; i++) if (vals[i] > distinct[t]) mask |= (1 << i);
            if (mask & 1) mask = (~mask) & (SZ - 1); // canonical: bit 0 = 0
            if (mask) W[mask] += gap;
        }
    }
    vector<int> masks;
    for (int mask = 1; mask < SZ; mask++) if (W[mask] > 0) masks.push_back(mask);
    int Lp = (int)masks.size();
    string out;
    if (Lp == 0) {
        // all landmarks identical: one all-zero coordinate
        out += "1\n";
        for (int i = 0; i < N; i++) out += "0\n";
        cout << out;
        return 0;
    }
    out += to_string(Lp);
    out += '\n';
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < Lp; j++) {
            if (j) out += ' ';
            out += to_string((masks[j] >> i & 1) ? W[masks[j]] : 0);
        }
        out += '\n';
    }
    cout << out;
    return 0;
}
