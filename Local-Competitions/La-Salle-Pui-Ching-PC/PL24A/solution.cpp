#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<char> tp(N + 2, 'X');
    vector<int> par(N + 2, 0);
    for (int i = 1; i <= N; i++) {
        char c;
        cin >> c;
        tp[i] = c;
        if (c == 'S' || c == 'J') cin >> par[i];
    }
    // Pareto frontier per cell: map m -> best time T. Invariant: as m
    // grows, T strictly grows (otherwise the smaller-m pair is
    // dominated: more boost and no more time beats it everywhere).
    vector<map<int, int>> fr(N + 2);
    using Node = tuple<int, int, int>; // (T, x, m)
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    auto relax = [&](int x, int m, int T) {
        auto &F = fr[x];
        auto it = F.lower_bound(m);
        // an existing pair with >= boost and <= time dominates the new one
        if (it != F.end() && it->second <= T) return;
        if (it != F.begin()) {
            auto pv = prev(it);
            if (pv->second <= T && pv->first <= m) {
                // pv has less boost but <= time: fine unless same m
                if (pv->first == m) return;
            }
        }
        auto cur = F.find(m);
        if (cur != F.end() && cur->second <= T) return;
        // erase pairs dominated by the new one (m' <= m, T' >= T)
        while (true) {
            auto jt = F.lower_bound(m);
            if (jt != F.begin()) {
                auto pv = prev(jt);
                if (pv->second >= T) {
                    F.erase(pv);
                    continue;
                }
            }
            break;
        }
        if (cur != F.end()) F.erase(cur);
        // also erase any pair with the same m handled above; pairs with
        // larger m keep larger T by the invariant, so they stay.
        F[m] = T;
        pq.emplace(T, x, m);
    };
    relax(1, 0, 0);
    int answer = -1;
    while (!pq.empty()) {
        auto [T, x, m] = pq.top();
        pq.pop();
        auto itf = fr[x].find(m);
        if (itf == fr[x].end() || itf->second != T) continue; // stale
        if (x == N) { answer = T; break; }
        if (tp[x] == 'S' && par[x] > m) relax(x, par[x], T);
        if (tp[x] == 'J') relax(par[x], 0, T + 1);
        int nm = m > 0 ? m - 1 : 0;
        int cost = m > 0 ? 1 : 2;
        if (x > 1) relax(x - 1, nm, T + cost);
        if (x < N) relax(x + 1, nm, T + cost);
    }
    cout << answer << "\n";
    return 0;
}
