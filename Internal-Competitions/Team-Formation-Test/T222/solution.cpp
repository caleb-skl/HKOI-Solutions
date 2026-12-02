#include <string>
#include <utility>
#include <vector>
using namespace std;

// T222 Wormhole
// A strip of N cells is folded in half repeatedly (all layers together);
// fold i+1 is possible iff the current length N / 2^i is even, so at most
// t = v2(N) folds. Direction U stacks the moving half above the stationary
// half, D below it. Travel between A and B is possible iff some fold
// sequence puts them in the same column; the cost is their distance in the
// final stack. We return the minimum distance over all sequences, plus a
// sequence attaining it.
//
// Position/layer dynamics (directions do not affect positions):
//   p_0(x) = x;  with L = N / 2^{i-1}, fold i sends p -> p if p < L/2
//   (stationary) and p -> L-1-p otherwise (moving).
// The layer after k folds is a k-bit number whose bit i-1 equals
//   gamma_i XOR (moving_{i+1} XOR ... XOR moving_k),
// where gamma_i = [dir_i = U] for a moving fold and [dir_i = D] for a
// stationary one (a later moving fold complements all earlier bits).
// Hence, writing delta_i = (moving_1^...^moving_{i-1})(A) XOR (same for B),
// for a fixed k the bits where the two layers can differ are exactly
// D(k) = { i <= k : delta_i != delta_{k+1} }, each contributing a freely
// signed +/- 2^{i-1}; folds outside D(k) contribute 0 whatever the
// directions. The minimum distance for this k is therefore
//   2^h - sum_{i <= k, delta_i != delta_{k+1}} 2^{i-1},
// with h the largest element of D(k) (0 if D(k) is empty), attained by
// signing the top term + and all other D(k) terms -. Minimise over all k
// with p_k(A) = p_k(B); ties keep the shortest sequence.

static long long gN;
static int gT; // v2(N): maximum number of folds

void init(long long N) {
    gN = N;
    gT = 0;
    while (((N >> gT) & 1LL) == 0 && gT < 61) gT++;
    // N >= 2 so this terminates; guard against N=0 (not in constraints)
    if (N == 0) gT = 0;
}

pair<long long, string> wormhole(long long A, long long B) {
    if (A == B) return {0, "Nil"};
    int t = gT;
    // per-cell fold data
    vector<int> mvA(t + 2, 0), mvB(t + 2, 0);   // 1-indexed moving_i
    vector<long long> pA(t + 1, 0), pB(t + 1, 0);
    pA[0] = A; pB[0] = B;
    for (int i = 1; i <= t; i++) {
        long long L = gN >> (i - 1);            // length before fold i
        long long half = L >> 1;
        mvA[i] = (pA[i - 1] >= half) ? 1 : 0;
        pA[i] = mvA[i] ? (L - 1 - pA[i - 1]) : pA[i - 1];
        mvB[i] = (pB[i - 1] >= half) ? 1 : 0;
        pB[i] = mvB[i] ? (L - 1 - pB[i - 1]) : pB[i - 1];
    }
    // delta_i for i = 1..t+1
    vector<int> delta(t + 3, 0);
    for (int i = 1; i <= t + 1; i++) {
        delta[i + 1] = delta[i] ^ (i <= t ? (mvA[i] ^ mvB[i]) : 0);
    }
    // prefix XORs of moving, for reconstruction: P_x(i) = mv_1 ^ ... ^ mv_{i-1}
    vector<int> preA(t + 3, 0), preB(t + 3, 0);
    for (int i = 1; i <= t + 1; i++) {
        preA[i + 1] = preA[i] ^ mvA[i];
        preB[i + 1] = preB[i] ^ mvB[i];
    }
    // scan k = 0..t
    long long sumNe[2] = {0, 0};
    int lastNe[2] = {0, 0};
    long long bestK = -1;
    int bestIdx = -1;
    for (int k = 0; k <= t; k++) {
        if (k >= 1) {
            int d = delta[k];
            for (int v = 0; v < 2; v++) if (d != v) {
                sumNe[v] += (1LL << (k - 1));
                lastNe[v] = k;
            }
        }
        if (pA[k] != pB[k]) continue;
        int Delta = delta[k + 1];
        int h = lastNe[Delta];
        long long K = (h == 0) ? 0 : ((2LL << (h - 1)) - sumNe[Delta]);
        // (2LL << (h-1)) = 2^h; note h <= 60 so this fits.
        if (bestK < 0 || K < bestK) { bestK = K; bestIdx = k; }
    }
    if (bestIdx < 0) return {-1, "Impossible"};
    int k = bestIdx;
    int Delta = delta[k + 1];
    int h = 0;
    for (int i = 1; i <= k; i++) if (delta[i] != Delta) h = i;
    string s;
    s.reserve(k);
    for (int i = 1; i <= k; i++) {
        char c = 'U';
        if (delta[i] != Delta) {
            int want = (i == h) ? 1 : -1;       // desired sign of the bit diff
            int eA = preA[k + 1] ^ preA[i];     // suffix XOR mv_i..mv_k for A
            int eB = preB[k + 1] ^ preB[i];
            // eA=1,eB=0: diff = 1-2u ; eA=0,eB=1: diff = 2u-1
            int u;
            if (eA == 1 && eB == 0) u = (want == 1) ? 0 : 1;
            else u = (want == 1) ? 1 : 0;       // eA=0, eB=1 (only remaining case in D)
            c = u ? 'U' : 'D';
        }
        s.push_back(c);
    }
    if (s.empty()) return {bestK, "Nil"};
    return {bestK, s};
}
