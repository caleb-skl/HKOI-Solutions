#include <bits/stdc++.h>
using namespace std;

// M2434 Colouriguessr (C++20 function task). Colour the N x M grid
// so that every oriented 2x2 block is distinct, using as few
// colours as possible. The archived construction is separable:
// c(i, j) = A_i + 16 * B_j, where A and B are both a De Bruijn
// sequence B(16, 2) — a cyclic sequence of length 256 over 16
// symbols in which every ordered pair of consecutive symbols is
// different. A 2x2 block then determines (A_i, A_{i+1}, B_j,
// B_{j+1}) exactly (low and high parts separate), hence determines
// (i, j), so all blocks are distinct. It uses 256 colours, scoring
// 15 + 40 * 32 / 256 = 20 under the task's formula. (16 colours
// would be information-theoretically tight — a 257 x 257 grid has
// exactly 16^4 blocks — and would require a De Bruijn torus; the
// separable construction is the clean explicit one archived here.)

static vector<int> deBruijn16() {
    // FKM algorithm for the lexicographically smallest De Bruijn
    // sequence B(16, 2), as a cycle of length 256.
    const int k = 16, n = 2;
    vector<int> a(k * n, 0), seq;
    function<void(int, int)> db = [&](int t, int p) {
        if (t > n) {
            if (n % p == 0) for (int i = 1; i <= p; i++) seq.push_back(a[i]);
            return;
        }
        a[t] = a[t - p];
        db(t + 1, p);
        for (int j = a[t - p] + 1; j < k; j++) {
            a[t] = j;
            db(t + 1, t);
        }
    };
    db(1, 1);
    return seq; // size 256
}

vector<vector<int>> colouring(int N, int M) {
    static vector<int> S = deBruijn16();
    vector<vector<int>> c(N, vector<int>(M));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            c[i][j] = S[i % 256] + 16 * S[j % 256];
    return c;
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    auto c = colouring(N, M);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (j) cout << ' ';
            cout << c[i][j];
        }
        cout << "\n";
    }
    set<array<int,4>> seen;
    set<int> colours;
    for (auto &row : c) for (int v : row) colours.insert(v);
    for (int i = 0; i + 1 < N; i++)
        for (int j = 0; j + 1 < M; j++) {
            array<int,4> blk = {c[i][j], c[i][j + 1], c[i + 1][j], c[i + 1][j + 1]};
            if (seen.count(blk)) {
                cout << "Incorrect. Colours of some 2x2 blocks are repeated\n";
                return 0;
            }
            seen.insert(blk);
        }
    int C = (int)colours.size();
    double score;
    if (C <= 16) score = 100;
    else if (C <= 32) score = 55 + 2.0 * (32 - C);
    else if (C <= 256) score = 15 + 40.0 * 32 / C;
    else if (C <= 66049) score = 5 + 15.0 * 256 / C;
    else score = 0;
    cout << "Correct. Used " << C << " colours, score = " << fixed << setprecision(3) << score << "\n";
    return 0;
}
#endif
