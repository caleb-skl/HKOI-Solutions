#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long C;
    if (!(cin >> N >> C)) return 0;
    vector<long long> A(N + 2, 0);
    for (int i = 1; i <= N; i++) cin >> A[i];
    vector<long long> S(N + 2, 0);
    for (int i = 1; i <= N; i++) S[i] = S[i - 1] + A[i];
    // 1) does the original order already lose?
    {
        long long P = C;
        bool lose = false;
        for (int i = 1; i <= N; i++) {
            if (P <= A[i]) { lose = true; break; }
            P = (i == 1) ? P - A[i] : P + A[i];
        }
        if (lose) { cout << 0 << "\n"; return 0; }
    }
    // 2) strong iff no rearrangement loses: N==1 handled by step 1 not losing;
    //    for N>=2: iff the two largest values sum to < C.
    if (N == 1) { cout << "Pac-man is strong!\n"; return 0; }
    {
        long long m1 = 0, m2 = 0;
        for (int i = 1; i <= N; i++) {
            if (A[i] > m1) { m2 = m1; m1 = A[i]; }
            else if (A[i] > m2) { m2 = A[i]; }
        }
        if (m1 + m2 < C) { cout << "Pac-man is strong!\n"; return 0; }
    }
    // base_i = C + S_{i-1} - A_i ; prefix/suffix minima
    const long long INF = (long long)4e18;
    vector<long long> base(N + 2, INF), pref(N + 2, INF), suff(N + 3, INF);
    for (int i = 1; i <= N; i++) base[i] = C + S[i - 1] - A[i];
    for (int i = 1; i <= N; i++) pref[i] = min(pref[i - 1], base[i]);
    for (int i = N; i >= 1; i--) suff[i] = min(suff[i + 1], base[i]);
    // 3) K = 1: move ghost x to the front; scan x ascending (lexicographic)
    for (int x = 1; x <= N; x++) {
        long long v = A[x];
        bool lose = false;
        if (v >= C) lose = true;
        if (x > 1 && pref[x - 1] - v <= 0) lose = true;
        if (x < N && suff[x + 1] - 2 * v <= 0) lose = true;
        if (lose) { cout << 1 << "\n" << x << "\n"; return 0; }
    }
    // sparse table for range-min over base
    int LG = 1;
    while ((1 << LG) <= N) LG++;
    vector<vector<long long>> st(LG, vector<long long>(N + 2, INF));
    for (int i = 1; i <= N; i++) st[0][i] = base[i];
    for (int j = 1; j < LG; j++)
        for (int i = 1; i + (1 << j) - 1 <= N; i++)
            st[j][i] = min(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
    vector<int> lgv(N + 2, 0);
    for (int i = 2; i <= N + 1; i++) lgv[i] = lgv[i / 2] + 1;
    auto rangeMin = [&](int l, int r) -> long long {
        if (l > r) return INF;
        int j = lgv[r - l + 1];
        return min(st[j][l], st[j][r - (1 << j) + 1]);
    };
    // 4) K = 2: ops (x, y): final order [y, x] ++ rest. Scan lexicographically.
    for (int x = 1; x <= N; x++) {
        for (int y = 1; y <= N; y++) {
            if (y == x) continue;
            bool lose = false;
            if (A[x] + A[y] >= C) lose = true; // fails at the second ghost
            else {
                long long best = INF;
                if (y < x) {
                    if (y > 1) best = min(best, pref[y - 1] + A[x] - A[y]);
                    best = min(best, rangeMin(y + 1, x - 1) + A[x] - 2 * A[y]);
                    if (x < N) best = min(best, suff[x + 1] - 2 * A[y]);
                } else {
                    if (x > 1) best = min(best, pref[x - 1] + A[x] - A[y]);
                    best = min(best, rangeMin(x + 1, y - 1) - A[y]);
                    if (y < N) best = min(best, suff[y + 1] - 2 * A[y]);
                }
                if (best <= 0) lose = true;
            }
            if (lose) { cout << 2 << "\n" << x << "\n" << y << "\n"; return 0; }
        }
    }
    // unreachable by the pair argument
    cout << "Pac-man is strong!\n";
    return 0;
}
