// M0523 Matty's Blocks
// Heights h[i][j] on a K x K table with row maxima S[i]
// (right-side view) and column maxima F[j] (front view).
// Most blocks: h[i][j] = min(S[i], F[j]) everywhere, which
// attains both views, so M = sum of min(S[i], F[j]).
// Fewest blocks: a stack satisfying row i's maximum has
// height exactly S[i]; one stack of height v can cover one
// row needing v and one column needing v, and heights do not
// interact, so for each v the number of stacks of height v
// is max(#rows with S = v, #cols with F = v), giving
// N = sum_v v * max(rows_v, cols_v).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int K;
    if (!(cin >> K)) return 0;
    vector<int> F(K), S(K);
    for (int j = 0; j < K; j++) cin >> F[j];
    for (int i = 0; i < K; i++) cin >> S[i];
    long long mx = 0;
    for (int i = 0; i < K; i++)
        for (int j = 0; j < K; j++) mx += min(S[i], F[j]);
    map<int, int> rows, cols;
    for (int v : S) if (v > 0) rows[v]++;
    for (int v : F) if (v > 0) cols[v]++;
    long long mn = 0;
    for (auto& [v, r] : rows) mn += (long long)v * max(r, cols[v]);
    for (auto& [v, c] : cols) if (!rows.count(v)) mn += (long long)v * c;
    cout << mn << ' ' << mx << "\n";
    return 0;
}
