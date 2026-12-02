// M2504 Psyche's Wardrobe
// Output D = min(N, M, K) and an ordering of all NMK outfits
// (a, b, c) such that within every block of D consecutive
// days all a's, all b's and all c's are distinct.  D cannot
// exceed min(N, M, K) (a block needs D distinct values in
// each coordinate).  Construction for D = N <= M, K (the
// other cases are symmetric, driving on the smallest
// coordinate): group the triples by (b - a mod M, c - a mod
// K); each group has exactly one triple per a in [0, N),
// and within a group the b's are N distinct residues mod M
// and the c's N distinct residues mod K.  Print group by
// group; groups have size exactly D, so they are the blocks.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;
    int D = min({N, M, K});
    cout << D << "\n";
    if (D == N) {
        for (int beta = 0; beta < M; beta++)
            for (int gamma = 0; gamma < K; gamma++)
                for (int a = 0; a < N; a++) {
                    int b = (a + beta) % M;
                    int c = (a + gamma) % K;
                    cout << a + 1 << ' ' << b + 1 << ' ' << c + 1 << "\n";
                }
    } else if (D == M) {
        for (int alpha = 0; alpha < N; alpha++)
            for (int gamma = 0; gamma < K; gamma++)
                for (int b = 0; b < M; b++) {
                    int a = (b + alpha) % N;
                    int c = (b + gamma) % K;
                    cout << a + 1 << ' ' << b + 1 << ' ' << c + 1 << "\n";
                }
    } else {
        for (int alpha = 0; alpha < N; alpha++)
            for (int beta = 0; beta < M; beta++)
                for (int c = 0; c < K; c++) {
                    int a = (c + alpha) % N;
                    int b = (c + beta) % M;
                    cout << a + 1 << ' ' << b + 1 << ' ' << c + 1 << "\n";
                }
    }
    return 0;
}
