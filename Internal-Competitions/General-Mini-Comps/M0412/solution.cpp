// M0412 Tomato
// Bad tomatoes spread to neighbours each unit of time, so at
// time t the bad set is the union of the intervals
// [x - t, x + t] (clipped to [1, N]) over the initially bad
// positions x.  N can approach 2^31, but T, M <= 8192, so for
// each t we merge the at most M intervals and sum their
// lengths: O(T * M log M) worst case, well within limits.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    int T, M;
    if (!(cin >> N >> T >> M)) return 0;
    vector<long long> x(M);
    for (int i = 0; i < M; i++) cin >> x[i];
    sort(x.begin(), x.end());
    x.erase(unique(x.begin(), x.end()), x.end());
    string out;
    vector<pair<long long, long long>> iv;
    for (int t = 1; t <= T; t++) {
        iv.clear();
        for (long long p : x) {
            long long lo = max(1LL, p - t);
            long long hi = min(N, p + t);
            if (!iv.empty() && lo <= iv.back().second + 1)
                iv.back().second = max(iv.back().second, hi);
            else
                iv.push_back({lo, hi});
        }
        long long total = 0;
        for (auto& e : iv) total += e.second - e.first + 1;
        out += to_string(total);
        out += '\n';
    }
    cout << out;
    return 0;
}
