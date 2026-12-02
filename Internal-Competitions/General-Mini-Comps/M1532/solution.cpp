// M1532 Inverse Problem 10
// Choose at most M positive integers summing to N whose total binary
// popcount is exactly M, using as few integers as possible.
// Write the answer's column sums s_k (how many of the c chosen integers
// have bit k set): then sum_k s_k * 2^k = N, sum_k s_k = M and
// 0 <= s_k <= c. With carries c_k defined by s_k + c_k = bit_k(N) +
// 2 c_{k+1}, the digit sum equals popcount(N) + sum_{k>=1} c_k, so for
// a given c the maximum achievable digit sum S_max(c) is computed by a
// carry DP with sliding-window maxima; every value between popcount(N)
// and S_max(c) is achievable (splitting a digit 2*2^k -> 2^{k+1} style
// moves change the sum by one). Feasibility of c is S_max(c) >= M;
// binary search gives the minimal c. Construction: backtrack the DP,
// merge digits down (s_k -= 2, s_{k+1} += 1 at the highest possible k)
// until the digit sum is exactly M, then distribute the bits of each
// column over the c integers (empty integers first).
#include <bits/stdc++.h>
using namespace std;
const int NEG = -1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, M;
    if (!(cin >> N >> M)) return 0;
    const int K = 42; // bit positions processed (enough to flush carries)
    auto bit = [&](int k) -> int { return (k < 63) ? (int)((N >> k) & 1LL) : 0; };
    int popN = __builtin_popcountll(N);

    // S_max(c): max digit sum with digits <= c; if parent != nullptr,
    // also records parent[k][c'] = previous carry achieving the max.
    vector<vector<int>> parent;
    auto Smax = [&](int c, bool store) -> int {
        vector<int> dp(c + 1, NEG), ndp(c + 1, NEG);
        dp[0] = 0;
        if (store) parent.assign(K, vector<int>(c + 1, -1));
        vector<int> par(c + 1, -1);
        for (int k = 0; k < K; k++) {
            int b = bit(k);
            fill(ndp.begin(), ndp.end(), NEG);
            fill(par.begin(), par.end(), -1);
            // sliding window max of dp over prev in [b + 2cp - c, b + 2cp]
            deque<int> dq;
            int addedUpTo = -1;
            for (int cp = 0; cp <= c; cp++) {
                int hiPrev = min(c, b + 2 * cp);
                int loPrev = b + 2 * cp - c;
                while (addedUpTo < hiPrev) {
                    addedUpTo++;
                    while (!dq.empty() && dp[dq.back()] <= dp[addedUpTo]) dq.pop_back();
                    dq.push_back(addedUpTo);
                }
                while (!dq.empty() && dq.front() < loPrev) dq.pop_front();
                if (!dq.empty() && dp[dq.front()] != NEG) {
                    ndp[cp] = dp[dq.front()] + cp;
                    par[cp] = dq.front();
                }
            }
            if (store) parent[k] = par;
            dp.swap(ndp);
        }
        return popN + dp[0];
    };

    int lo = 1, hi = (int)M;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (Smax(mid, false) >= M) hi = mid; else lo = mid + 1;
    }
    int c = lo;
    Smax(c, true);
    // backtrack carries c_0..c_K
    vector<int> carry(K + 1, 0);
    carry[K] = 0;
    for (int k = K - 1; k >= 0; k--) {
        carry[k] = parent[k][carry[k + 1]];
    }
    vector<long long> s(K + 1, 0);
    long long sumS = 0;
    for (int k = 0; k < K; k++) {
        s[k] = (long long)bit(k) + 2LL * carry[k + 1] - carry[k];
        sumS += s[k];
    }
    // merge digits down until the digit sum is exactly M
    while (sumS > M) {
        int k = K - 1;
        while (k >= 0 && s[k] < 2) k--;
        // a mergeable position always exists while sumS > popcount(N)
        s[k] -= 2;
        s[k + 1] += 1;
        sumS -= 1;
    }
    // distribute bits to c integers
    vector<long long> val(c, 0);
    vector<int> usedStamp(c, 0);
    int stamp = 0;
    queue<int> emptyRows;
    for (int r = 0; r < c; r++) emptyRows.push(r);
    vector<char> isEmpty(c, 1);
    int ptr = 0;
    for (int k = 0; k <= K; k++) {
        long long need = s[k];
        if (need == 0) continue;
        stamp++;
        while (need > 0 && !emptyRows.empty()) {
            int r = emptyRows.front(); emptyRows.pop();
            if (!isEmpty[r]) continue;
            isEmpty[r] = 0;
            usedStamp[r] = stamp;
            val[r] += (1LL << k);
            need--;
        }
        while (need > 0) {
            int r = ptr;
            ptr = (ptr + 1) % c;
            if (usedStamp[r] == stamp) continue;
            usedStamp[r] = stamp;
            if (isEmpty[r]) isEmpty[r] = 0;
            val[r] += (1LL << k);
            need--;
        }
    }
    for (int r = 0; r < c; r++) cout << val[r] << "\n";
    return 0;
}
