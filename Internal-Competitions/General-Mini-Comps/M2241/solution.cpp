// M2241 Cutting String
//
// The value of a string x is its letters (a = 1, ..., z = 26) read as a
// base-H number, taken mod M: value(x) = (sum_k v_k * H^{L-1-k}) mod M.
// Cut S into contiguous pieces to maximise the sum of the piece values.
//
// The key is that M is small (27 <= M <= 400), so a piece's value has
// only M possible outcomes. DP over (position, hash of the open piece):
// f[h] = the maximum total of the values of the pieces already closed
// within the processed prefix, given that the current last (still open)
// piece has hash h. For the next character c there are two moves:
//   - extend the open piece: h -> (h * H + c) mod M, total unchanged
//     (different h may collide here when gcd(H, M) > 1; keep the max);
//   - close the open piece and start a new one with this character:
//     the new hash is c mod M and the total grows by h, so the best
//     such move uses max_h (f[h] + h), a single scalar per position.
// Starting from f[0] = 0 (the empty open piece) and finally closing the
// last piece gives the answer max_h (f[h] + h). Each position costs
// O(M), so the total is O(N * M) time and O(M) memory.
#include <string>
#include <vector>
#include <algorithm>

long long maximum_sum(int N, int H, int M, std::string S) {
    const long long NEG = -(1LL << 60);
    const long long Hm = (long long)H % M;
    std::vector<long long> cur(M, NEG), nxt(M, NEG);
    cur[0] = 0;  // empty open piece, hash 0, nothing closed yet
    for (int i = 0; i < N; i++) {
        const long long c = (long long)(S[i] - 'a' + 1);
        std::fill(nxt.begin(), nxt.end(), NEG);
        long long bestClose = NEG;  // max over h of cur[h] + h
        for (int h = 0; h < M; h++) {
            if (cur[h] == NEG) continue;
            if (cur[h] + h > bestClose) bestClose = cur[h] + h;
            int nh = (int)((h * Hm + c) % M);
            if (cur[h] > nxt[nh]) nxt[nh] = cur[h];
        }
        int startHash = (int)(c % M);
        if (bestClose > nxt[startHash]) nxt[startHash] = bestClose;
        cur.swap(nxt);
    }
    long long ans = 0;
    for (int h = 0; h < M; h++)
        if (cur[h] != NEG) ans = std::max(ans, cur[h] + h);
    return ans;
}
