// APIO 2016 "Gap" (interactive).
// A strictly increasing hidden array a[0..N-1] can
// be probed with MinMax(S, T, &mn, &mx), which sets
// mn/mx to the smallest/largest a_i inside [S, T],
// or to -1/-1 if there is none. findGap returns
// the largest difference between consecutive
// elements.
//
// Strategy: one query over the whole range gives
// lo = a[0] and hi = a[N-1]. The answer is at
// least d = max(1, (hi - lo) / (N - 1)). Split
// [lo, hi] into consecutive blocks of length d;
// any gap inside one block is < d, so only gaps
// between consecutive non-empty blocks matter:
// scan the blocks, remembering the largest element
// seen so far, and maximise block_min - prev_max.
// About N + 2 queries.

#include <bits/stdc++.h>
using namespace std;

// Provided by the judge's grader (declared here so
// this file also builds standalone for the local
// test harness below).
void MinMax(long long S, long long T, long long *min_val, long long *max_val);

long long findGap(int T, int N) {
    (void)T;
    if (N <= 1) return 0;
    long long lo, hi;
    MinMax(0, (long long)4e18, &lo, &hi);
    if (N == 2) return hi - lo;
    long long d = (hi - lo) / (N - 1);
    if (d == 0) d = 1;
    long long ans = 0;
    long long prev_max = lo;
    for (long long start = lo + 1; start <= hi; ) {
        long long end = start + d - 1;
        if (end > hi) end = hi;
        long long mn, mx;
        MinMax(start, end, &mn, &mx);
        if (mn != -1) {
            ans = max(ans, mn - prev_max);
            prev_max = mx;
        }
        start = end + 1;
    }
    return ans;
}

#ifdef LOCAL_TEST
// Mock grader for local verification only.
static vector<long long> A;
static long long queries = 0;
void MinMax(long long S, long long T, long long *min_val, long long *max_val) {
    ++queries;
    long long mn = -1, mx = -1;
    for (long long v : A) {
        if (v >= S && v <= T) {
            if (mn == -1 || v < mn) mn = v;
            if (mx == -1 || v > mx) mx = v;
        }
    }
    *min_val = mn;
    *max_val = mx;
}
int main() {
    mt19937_64 rng(163);
    for (int tc = 0; tc < 300; ++tc) {
        int N = 2 + (int)(rng() % 30);
        A.clear();
        long long cur = (long long)(rng() % 5);
        for (int i = 0; i < N; ++i) {
            A.push_back(cur);
            cur += 1 + (long long)(rng() % 20);
        }
        long long expect = 0;
        for (int i = 1; i < N; ++i) expect = max(expect, A[i] - A[i - 1]);
        queries = 0;
        long long got = findGap(2, N);
        if (got != expect) {
            printf("MISMATCH tc=%d got=%lld expect=%lld\n", tc, got, expect);
            return 1;
        }
    }
    A = {2, 3, 6, 8};
    long long got = findGap(2, 4);
    printf("page example: %lld (expect 3)\n", got);
    printf("all 300 random tests passed\n");
    return 0;
}
#endif
