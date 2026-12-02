// M1023 Seating Plan
// Choose K of the N positions to maximise the smallest distance
// between adjacent chosen positions: sort the positions and
// binary-search the gap d; a greedy scan (take the leftmost
// position, then repeatedly the first position at least d beyond
// the last taken) decides whether K positions fit with all gaps
// >= d.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> x(N);
    for (int i = 0; i < N; i++) cin >> x[i];
    sort(x.begin(), x.end());
    auto feasible = [&](long long d) {
        int cnt = 1;
        long long last = x[0];
        for (int i = 1; i < N; i++) {
            if (x[i] - last >= d) {
                cnt++;
                last = x[i];
                if (cnt >= K) return true;
            }
        }
        return cnt >= K;
    };
    long long lo = 0, hi = x.back() - x.front();
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (feasible(mid)) lo = mid;
        else hi = mid - 1;
    }
    cout << lo << "\n";
    return 0;
}
