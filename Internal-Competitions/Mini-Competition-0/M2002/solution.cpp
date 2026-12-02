// M2002 Corona and Movies
// For each day's movie list, find the cheapest single
// service whose catalogue covers the whole list, or -1.
// Catalogues are bitsets of M <= 100 movies; services are
// scanned in increasing cost order so the first covering
// service is the answer; identical lists are memoised.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, Q;
    if (!(cin >> N >> M >> Q)) return 0;
    vector<int> C(N);
    for (auto& c : C) cin >> c;
    int W = (M + 63) / 64;
    vector<vector<unsigned long long>> cat(N, vector<unsigned long long>(W, 0));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) {
            int w;
            cin >> w;
            if (w) cat[i][j / 64] |= 1ULL << (j % 64);
        }
    vector<int> order(N);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return C[a] < C[b]; });
    map<vector<unsigned long long>, int> memo;
    for (int q = 0; q < Q; q++) {
        int L;
        cin >> L;
        vector<unsigned long long> need(W, 0);
        for (int j = 0; j < L; j++) {
            int p;
            cin >> p;
            --p;
            need[p / 64] |= 1ULL << (p % 64);
        }
        auto it = memo.find(need);
        int ans;
        if (it != memo.end()) {
            ans = it->second;
        } else {
            ans = -1;
            for (int s : order) {
                bool ok = true;
                for (int w = 0; w < W; w++)
                    if ( (cat[s][w] & need[w]) != need[w] ) { ok = false; break; }
                if (ok) { ans = C[s]; break; }
            }
            memo[need] = ans;
        }
        cout << ans << "\n";
    }
    return 0;
}
