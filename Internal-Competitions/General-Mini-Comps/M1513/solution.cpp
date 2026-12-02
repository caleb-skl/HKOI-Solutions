// M1513 Advanced Optimization Coding
// Contestant i is content iff L_i <= k <= R_i, where k is the TOTAL
// number of accepted contestants. Find the maximum k such that at
// least k intervals contain k. Sweep k from 1 to N with interval
// add/remove events (R_i clamped to N); the active count is constant
// between consecutive event points, so on each segment [lo, hi] with
// active count c the best feasible k is min(c, hi) when >= lo.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<pair<int, int>> events; // (position, delta)
    events.reserve(2LL * N);
    for (int i = 0; i < N; i++) {
        long long L, R;
        cin >> L >> R;
        if (L > N) continue; // k <= N < L: never active
        long long Rc = min<long long>(R, N);
        events.push_back({(int)L, +1});
        if (Rc + 1 <= N) events.push_back({(int)(Rc + 1), -1});
    }
    sort(events.begin(), events.end());
    long long active = 0;
    int answer = 0;
    size_t i = 0;
    while (i < events.size()) {
        int pos = events[i].first;
        // segment before pos: [prevPos, pos-1] handled in previous step;
        // first apply all events at pos, then the segment starting at pos
        while (i < events.size() && events[i].first == pos) {
            active += events[i].second;
            i++;
        }
        int hi = (i < events.size()) ? events[i].first - 1 : N;
        if (active > 0 && hi >= pos) {
            long long cand = min(active, (long long)hi);
            if (cand >= pos && cand > answer) answer = (int)cand;
        }
    }
    cout << answer << "\n";
    return 0;
}
