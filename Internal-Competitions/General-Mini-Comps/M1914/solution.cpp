// M1914 Nuclear Fusionist (variant B)
//
// Given distinct proton counts P_1 < ... < P_N, choose a positive integer K
// to minimise the number of distinct values in P ∪ (P + K); break ties by
// choosing the smallest K. Output K, the count M, and the distinct values.
//
// A value survives as a duplicate exactly when P_i + K is again in P, so
//   M = 2N - #{i : P_i + K ∈ P} = 2N - #{pairs (i, j) : P_j - P_i = K}.
// Minimising M therefore means maximising the number of pairs at difference
// K, which only pairwise differences can achieve (any other K gives M = 2N).
// Count all O(N^2) pair differences in a hash map, take the most frequent
// (smallest on ties), then merge P and P + K. For N = 1 there is no pair;
// the answer is K = 1, M = 2 by the tie rule.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    vector<long long> P(N);
    for (int i = 0; i < N; ++i) cin >> P[i];
    sort(P.begin(), P.end());  // statement guarantees increasing; be safe

    long long bestK = 1;  // also the correct answer for N == 1
    if (N >= 2) {
        unordered_map<long long, int> cnt;
        cnt.reserve((size_t)N * N / 2);
        for (int i = 0; i < N; ++i)
            for (int j = i + 1; j < N; ++j)
                ++cnt[P[j] - P[i]];
        int bestCount = -1;
        for (const auto& [d, c] : cnt) {
            if (c > bestCount || (c == bestCount && d < bestK)) {
                bestCount = c;
                bestK = d;
            }
        }
    }

    // Merge the two sorted lists P and P + bestK, dropping duplicates.
    vector<long long> uni;
    uni.reserve(2 * (size_t)N);
    int i = 0, j = 0;
    while (i < N && j < N) {
        long long a = P[i], b = P[j] + bestK;
        if (a < b) { uni.push_back(a); ++i; }
        else if (b < a) { uni.push_back(b); ++j; }
        else { uni.push_back(a); ++i; ++j; }
    }
    while (i < N) uni.push_back(P[i++]);
    while (j < N) uni.push_back(P[j++] + bestK);

    cout << bestK << ' ' << uni.size() << '\n';
    for (size_t t = 0; t < uni.size(); ++t) {
        if (t) cout << ' ';
        cout << uni[t];
    }
    cout << '\n';
    return 0;
}
