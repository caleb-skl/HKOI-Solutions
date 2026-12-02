#include <bits/stdc++.h>
using namespace std;

// PC2515: maximise the XOR of two monotone path values bit
// by bit from the most significant end. Both paths advance
// along anti-diagonals; the state is the set of reachable
// pairs (Alice's cell, Bob's cell) on the current diagonal
// consistent with the XOR prefix fixed so far. At each
// step, expand every pair by one move (right/down for each
// path), then keep only the pairs whose next XOR bit is 1
// if any exist (else those with 0). The frontier is stored
// as one bitset per Alice row over Bob's rows (absolute row
// indices), so an expansion is a few word operations per
// row: trans(X) = X | (X << 1) accounts for Bob moving
// right (row unchanged) or down (row + 1).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<char>> A(N, vector<char>(M));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) {
            int x; cin >> x; A[i][j] = (char)x;
        }
    int L = N + M - 1;
    int W = (N + 64) / 64;
    vector<vector<unsigned long long>> F(N, vector<unsigned long long>(W, 0));
    vector<vector<unsigned long long>> G(N, vector<unsigned long long>(W, 0));
    F[0][0] = 1ULL;  // both paths on cell (0,0), diagonal 0
    string ans;
    ans.reserve(L);
    ans.push_back('0');  // step 0: both paths visit (0,0), XOR bit 0
    vector<unsigned long long> tmp(W), ones(W), zerosB(W), validMask(W);
    for (int k = 0; k + 1 < L; k++) {
        int nk = k + 1;
        int lo = max(0, nk - (M - 1)), hi = min(N - 1, nk);
        int loPrev = max(0, k - (M - 1)), hiPrev = min(N - 1, k);
        // expand F (diagonal k) into G (diagonal nk)
        for (int i = 0; i < N; i++) fill(G[i].begin(), G[i].end(), 0ULL);
        for (int i = lo; i <= hi; i++) {
            // sources: Alice at row i (right move) or row i-1 (down move) on diagonal k
            for (int w = 0; w < W; w++) tmp[w] = 0;
            if (i >= loPrev && i <= hiPrev) {
                for (int w = 0; w < W; w++) tmp[w] |= F[i][w];
            }
            if (i - 1 >= loPrev && i - 1 <= hiPrev) {
                for (int w = 0; w < W; w++) tmp[w] |= F[i - 1][w];
            }
            // Bob moves: bitset | (bitset << 1)
            for (int w = 0; w < W; w++) {
                unsigned long long shifted = tmp[w] << 1;
                if (w > 0) shifted |= tmp[w - 1] >> 63;
                G[i][w] = shifted | tmp[w];
            }
        }
        // valid Bob rows on diagonal nk: [lo, hi]
        fill(validMask.begin(), validMask.end(), 0ULL);
        for (int r = lo; r <= hi; r++) validMask[r >> 6] |= 1ULL << (r & 63);
        fill(ones.begin(), ones.end(), 0ULL);
        for (int r = lo; r <= hi; r++)
            if (A[r][nk - r]) ones[r >> 6] |= 1ULL << (r & 63);
        for (int w = 0; w < W; w++) zerosB[w] = validMask[w] & ~ones[w];
        // does any reachable pair give XOR bit 1?
        bool hasOne = false;
        for (int i = lo; i <= hi && !hasOne; i++) {
            const auto& mask = A[i][nk - i] ? zerosB : ones;
            for (int w = 0; w < W; w++)
                if (G[i][w] & mask[w]) { hasOne = true; break; }
        }
        ans.push_back(hasOne ? '1' : '0');
        // filter G to the chosen bit and mask Bob rows
        for (int i = lo; i <= hi; i++) {
            const auto& keep = hasOne ? (A[i][nk - i] ? zerosB : ones)
                                      : (A[i][nk - i] ? ones : zerosB);
            for (int w = 0; w < W; w++) G[i][w] &= keep[w];
        }
        F.swap(G);
    }
    cout << ans << "\n";
    return 0;
}
