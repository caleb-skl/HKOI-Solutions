// M0832 Cut the Trees
// Largest axis-aligned square whose total is at most K.
// Tree counts are non-negative, so feasibility is monotone in
// the side length: binary search the side, checking all squares
// of that side in O(N * M) with a 2D prefix sum.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    long long K;
    if (!(cin >> N >> M >> K)) return 0;
    vector<vector<long long>> ps(N + 1, vector<long long>(M + 1, 0));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            long long v;
            cin >> v;
            ps[i + 1][j + 1] = v + ps[i][j + 1] + ps[i + 1][j] - ps[i][j];
        }
    }
    auto squareSum = [&](int r, int c, int s) {
        return ps[r + s][c + s] - ps[r][c + s] - ps[r + s][c] + ps[r][c];
    };
    auto feasible = [&](int s) {
        if (s == 0) return true;
        for (int r = 0; r + s <= N; r++)
            for (int c = 0; c + s <= M; c++)
                if (squareSum(r, c, s) <= K) return true;
        return false;
    };
    int lo = 0, hi = min(N, M);
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (feasible(mid)) lo = mid;
        else hi = mid - 1;
    }
    cout << lo << "\n";
    return 0;
}
