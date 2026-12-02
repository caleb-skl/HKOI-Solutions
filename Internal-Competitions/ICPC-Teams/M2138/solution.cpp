// M2138 Ivan Loves Tacoyaki+
// Lights Out on an N x M board (N, M <= 20): pressing a cell
// flips it and its edge-neighbours. Only the parity of presses
// per cell matters, so the task is a linear system over GF(2)
// with one variable per cell; any solution uses at most
// N * M <= 400 presses, which is < 1000 as required. Solve by
// Gaussian elimination with bitsets; if the system is
// inconsistent, print the give-up message.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) cin >> g[i];
    int V = N * M;
    // Augmented matrix rows: coefficients + rhs. rhs = 1 where the cell is X.
    vector<vector<unsigned long long>> a(V, vector<unsigned long long>(V / 64 + 2, 0));
    auto setBit = [&](int row, int col) { a[row][col >> 6] |= 1ULL << (col & 63); };
    auto getBit = [&](int row, int col) { return (int)((a[row][col >> 6] >> (col & 63)) & 1ULL); };
    const int di[5] = {-1, 1, 0, 0, 0};
    const int dj[5] = {0, 0, -1, 1, 0};
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) {
            int row = r * M + c;
            for (int k = 0; k < 5; k++) {
                int nr = r + di[k], nc = c + dj[k];
                if (nr >= 0 && nr < N && nc >= 0 && nc < M) setBit(row, nr * M + nc);
            }
            if (g[r][c] == 'X') setBit(row, V);  // rhs in column V
        }
    }
    int W = V / 64 + 2;
    vector<int> where(V, -1);
    int row = 0;
    for (int col = 0; col < V && row < V; col++) {
        int sel = -1;
        for (int i = row; i < V; i++) if (getBit(i, col)) { sel = i; break; }
        if (sel == -1) continue;
        swap(a[sel], a[row]);
        where[col] = row;
        for (int i = 0; i < V; i++) {
            if (i != row && getBit(i, col)) {
                for (int w = 0; w < W; w++) a[i][w] ^= a[row][w];
            }
        }
        row++;
    }
    vector<int> x(V, 0);
    for (int i = 0; i < V; i++) {
        if (where[i] != -1) x[i] = getBit(where[i], V);
        else x[i] = 0;
    }
    // Consistency: any all-zero coefficient row with rhs 1 means impossible.
    for (int i = 0; i < V; i++) {
        bool allzero = true;
        for (int col = 0; col < V; col++) if (getBit(i, col)) { allzero = false; break; }
        if (allzero && getBit(i, V)) {
            cout << "Don't waste time, just eat it!\n";
            return 0;
        }
    }
    vector<pair<int,int>> ops;
    for (int i = 0; i < V; i++) if (x[i]) ops.push_back({i / M + 1, i % M + 1});
    cout << ops.size() << "\n";
    for (auto& p : ops) cout << p.first << ' ' << p.second << "\n";
    return 0;
}
