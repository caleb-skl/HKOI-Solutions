// T243 Round Table Knights
// M = 2^N - 1 knights in a circle; you are inserted into a uniformly random gap.
// Each round you fight your clockwise or counterclockwise neighbour and win iff
// your strength is strictly greater, absorbing the loser's strength. The other
// knights form a path once you and your opponent are removed, and pair up in the
// unique perfect adjacent matching (consecutive pairs); winners keep their order
// and absorb the loser's strength.
//
// Key structure: after t rounds you have absorbed a contiguous arc of 2^t - 1
// knights, and the remaining knights are partitioned into consecutive blocks of
// size 2^t tiling the complementary arc (aligned to its ends). So a game state
// is just an interval (L, R) of length 2^t - 1 on the tripled circle, your two
// neighbours are the two end blocks, and your absorbed sum is the interval sum.
//
// need_k(L, t) = minimum initial strength T that wins k more rounds from the
// interval starting at L of length 2^t - 1:
//   need_0 = -INF
//   need_k = min over the two neighbour blocks b of
//            max(block_sum - absorbed_sum + 1, need_{k-1}(expanded interval))
// computed level by level from t = N down to 0. At t = 0 this gives, for every
// gap g and every k, the threshold tau[g][k]. Then
//   query(T) = sum_k (V[k] - V[k-1]) * #{g : tau[g][k] <= T},
// answered with one binary search per k after sorting the thresholds.
#include <bits/stdc++.h>
using namespace std;

namespace {
const long long NEG = (long long)-4e18;
const long long POS = (long long)4e18;
int n_;            // rounds
int m_;            // 2^N - 1 knights
vector<long long> pref_;  // prefix sums over the tripled circle, size 3M+1
vector<long long> V_;     // prizes, V_[0] = 0
vector<vector<long long>> tau_;  // tau_[k] sorted thresholds over gaps, k = 1..N

inline long long rangeSum(int l, int r) {  // inclusive, on tripled array
    return pref_[r + 1] - pref_[l];
}
}  // namespace

void init(int N, vector<int> S, vector<int> V) {
    n_ = N;
    m_ = (1 << N) - 1;
    V_.assign(N + 1, 0);
    for (int i = 1; i <= N; i++) V_[i] = V[i];
    int M = m_;
    pref_.assign(3 * M + 1, 0);
    for (int i = 0; i < 3 * M; i++) pref_[i + 1] = pref_[i] + S[i % M];

    // Level t: intervals of length 2^t - 1, starts L in [lo_t, 2M),
    // lo_t = M - (2^t - 1). Entry [L][k] for k = 0..N-t.
    // We iterate t = N down to 0, keeping only the previous (t+1) level.
    vector<long long> nxt, cur;
    int nxtLo = 0, nxtK = 0;  // level N: only k = 0, value NEG
    {
        int cnt = 2 * M - 0;
        nxt.assign(cnt * 1, NEG);
        nxtLo = 0;
        nxtK = 0;
    }
    vector<long long> level0;  // thresholds source at t = 0
    for (int t = N - 1; t >= 0; t--) {
        int len = (1 << t) - 1;        // interval length at level t
        int b = len + 1;               // neighbour block size 2^t
        int lo = M - len;
        int cnt = 2 * M - lo;
        int K = N - t;                 // k = 0..K
        cur.assign((size_t)cnt * (K + 1), NEG);
        for (int li = 0; li < cnt; li++) {
            int L = lo + li;
            long long absorbed = rangeSum(L, L + len - 1);  // len=0 -> empty sum
            if (len == 0) absorbed = 0;
            long long blockR = rangeSum(L + len, L + len + b - 1);  // clockwise block (R+1 .. R+b)
            long long blockL = rangeSum(L - b, L - 1);              // counterclockwise block
            // next-level indices: right expansion keeps start L; left expansion starts at L - b.
            size_t baseR = (size_t)(L - nxtLo) * (nxtK + 1);
            size_t baseL = (size_t)(L - b - nxtLo) * (nxtK + 1);
            size_t base = (size_t)li * (K + 1);
            cur[base + 0] = NEG;
            for (int k = 1; k <= K; k++) {
                long long best = POS;
                long long needR = (k - 1 <= nxtK) ? nxt[baseR + (k - 1)] : POS;
                long long needL = (k - 1 <= nxtK) ? nxt[baseL + (k - 1)] : POS;
                best = min(best, max(blockR - absorbed + 1, needR));
                best = min(best, max(blockL - absorbed + 1, needL));
                cur[base + k] = best;
            }
        }
        nxt.swap(cur);
        nxtLo = lo;
        nxtK = K;
        if (t == 0) level0 = nxt;
    }
    // Collect thresholds per k over gaps: level-0 starts L in [M, 2M).
    tau_.assign(N + 1, {});
    for (int k = 1; k <= N; k++) {
        tau_[k].reserve(M);
        for (int li = 0; li < M; li++) {
            size_t base = (size_t)((M + li) - nxtLo) * (nxtK + 1);
            tau_[k].push_back(level0[base + k]);
        }
        sort(tau_[k].begin(), tau_[k].end());
    }
}

long long query(int T) {
    long long ans = 0;
    for (int k = 1; k <= n_; k++) {
        long long cnt = upper_bound(tau_[k].begin(), tau_[k].end(), (long long)T) - tau_[k].begin();
        ans += (V_[k] - V_[k - 1]) * cnt;
    }
    return ans;
}
