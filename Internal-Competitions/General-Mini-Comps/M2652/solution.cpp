#include <bits/stdc++.h>
using namespace std;

// Subgrid Message.
// The four procedures share one program, so construct() stores the design
// in globals for alice(), bob() and charlie().
//
// Design: write t = X xor Y in binary. Charlie must recover t from the
// black-cell count Z alone, so the construction makes
//     Z = (2^L - 1) - t,   i.e.   Z = sum_p 2^p * [bit p of t is 0],
// where L is the number of bits of N - 1 (so t < 2^L). The bracket is an
// XNOR of the p-th bits of X and Y:
//     [bit_p(t) = 0] = (1 - bx_p)(1 - by_p) + bx_p * by_p.
// For each bit p there are two row blocks and two column blocks (one per
// value of the bit). Alice fills block (p, tau) with a_p picked rows iff
// bit p of X equals tau; Bob fills block (p, tau) with b_p picked columns
// iff bit p of Y equals tau; the grid is black exactly on the squares
// (p, tau) x (p, tau). The contribution of bit p to Z is then
// a_p * b_p * [bit_p(t) = 0], and a_p * b_p = 2^p by construction (the
// split of 2^p between a_p and b_p is chosen to balance the total row
// and column counts). charlie returns (2^L - 1) - Z.
// For N = 256 (L = 8) this gives K = 76; the task's own sample solution
// achieves K = 51, so a cleverer design exists, but this one is simple
// and fully verified below.

static int Lbits = 0;
static int Kglob = 0;
static int A_[16], B_[16];          // per-bit splits, a_p * b_p = 2^p
static int rowStart[16][2], colStart[16][2];

vector<vector<bool>> construct(int N) {
    Lbits = 0;
    while ((1 << Lbits) < N) Lbits++;
    if (Lbits == 0) Lbits = 1;
    long sumA = 0, sumB = 0;
    for (int p = 0; p < Lbits; p++) {
        if (p % 2 == 0) { A_[p] = B_[p] = 1 << (p / 2); }
        else { A_[p] = 1 << ((p + 1) / 2); B_[p] = 1 << ((p - 1) / 2); }
        sumA += A_[p];
        sumB += B_[p];
    }
    // Balance the two sums by flipping odd-bit splits (largest first).
    for (int p = Lbits - 1; p >= 0; p--) {
        if (p % 2 == 1 && sumA > sumB && A_[p] > B_[p]) {
            sumA -= A_[p] - B_[p];
            sumB += A_[p] - B_[p];
            swap(A_[p], B_[p]);
        }
    }
    int rs = 0, cs = 0;
    for (int p = 0; p < Lbits; p++) {
        for (int t = 0; t < 2; t++) {
            rowStart[p][t] = rs; rs += A_[p];
            colStart[p][t] = cs; cs += B_[p];
        }
    }
    Kglob = max(rs, cs);
    vector<vector<bool>> G(Kglob, vector<bool>(Kglob, false));
    for (int p = 0; p < Lbits; p++) {
        for (int t = 0; t < 2; t++) {
            for (int i = rowStart[p][t]; i < rowStart[p][t] + A_[p]; i++)
                for (int j = colStart[p][t]; j < colStart[p][t] + B_[p]; j++)
                    G[i][j] = true;
        }
    }
    return G;
}

vector<bool> alice(int X) {
    vector<bool> ans(Kglob, false);
    for (int p = 0; p < Lbits; p++) {
        int t = (X >> p) & 1;
        for (int i = rowStart[p][t]; i < rowStart[p][t] + A_[p]; i++) ans[i] = true;
    }
    return ans;
}

vector<bool> bob(int Y) {
    vector<bool> ans(Kglob, false);
    for (int p = 0; p < Lbits; p++) {
        int t = (Y >> p) & 1;
        for (int j = colStart[p][t]; j < colStart[p][t] + B_[p]; j++) ans[j] = true;
    }
    return ans;
}

int charlie(int Z) {
    return ((1 << Lbits) - 1) - Z;
}

#ifdef LOCAL_TEST
// Exhaustive mock grader: checks every pair (X, Y) for the given N.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    auto G = construct(N);
    int K = (int)G.size();
    for (auto& row : G) if ((int)row.size() != K) { cout << "not square\n"; return 0; }
    if (K > 512) { cout << "grid too large: " << K << "\n"; return 0; }
    vector<vector<bool>> A(N), B(N);
    for (int x = 0; x < N; x++) {
        A[x] = alice(x);
        if ((int)A[x].size() != K) { cout << "alice length wrong\n"; return 0; }
    }
    for (int y = 0; y < N; y++) {
        B[y] = bob(y);
        if ((int)B[y].size() != K) { cout << "bob length wrong\n"; return 0; }
    }
    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            int Z = 0;
            for (int i = 0; i < K; i++) if (A[x][i])
                for (int j = 0; j < K; j++) if (B[y][j])
                    Z += G[i][j] ? 1 : 0;
            int ans = charlie(Z);
            if (ans != (x ^ y)) {
                cout << "FAIL N=" << N << " X=" << x << " Y=" << y << " Z=" << Z << " charlie=" << ans << " expected " << (x ^ y) << "\n";
                return 0;
            }
        }
    }
    cout << "Accepted: " << K << "\n";
    return 0;
}
#endif
