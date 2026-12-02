// M0621 Kill Note
// Killer j copies the member list cyclically from just after
// his own position, skipping himself, finishing one name per
// second while alive.  Killer i's name is first written by
// killer j at time delta = (p_i - p_j) mod M (in 1..M-1);
// later cycles can never matter, because if j is alive at
// delta the write kills i (death 0.5 s later), and if j is
// already dead by then he writes nothing ever again.  So all
// N(N-1) first-write events, processed in increasing time
// order (writes at the same second are simultaneous: a killer
// written at time t still completes his own name at t), give
// every death.  At most one killer can survive -- each pair
// would otherwise have written each other -- and he is listed
// last; simultaneous deaths are ordered by label.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> p(N + 1);
    for (int i = 1; i <= N; i++) cin >> p[i];
    struct Ev { long long t; int writer, victim; };
    vector<Ev> evs;
    evs.reserve((size_t)N * (N - 1));
    for (int j = 1; j <= N; j++) {
        for (int i = 1; i <= N; i++) {
            if (i == j) continue;
            long long delta = (p[i] - p[j]) % M;
            if (delta <= 0) delta += M;
            evs.push_back({delta, j, i});
        }
    }
    sort(evs.begin(), evs.end(), [](const Ev& a, const Ev& b) { return a.t < b.t; });
    vector<long long> deathWrite(N + 1, -1); // time the killer's name was written; -1 = alive
    size_t k = 0;
    while (k < evs.size()) {
        size_t k2 = k;
        while (k2 < evs.size() && evs[k2].t == evs[k].t) k2++;
        vector<int> kills;
        for (size_t e = k; e < k2; e++) {
            int j = evs[e].writer, i = evs[e].victim;
            bool writerAlive = (deathWrite[j] == -1 || deathWrite[j] >= evs[e].t);
            if (writerAlive && deathWrite[i] == -1) kills.push_back(i);
        }
        for (int i : kills) deathWrite[i] = evs[k].t;
        k = k2;
    }
    vector<int> order;
    for (int i = 1; i <= N; i++) order.push_back(i);
    sort(order.begin(), order.end(), [&](int a, int b) {
        long long da = deathWrite[a], db = deathWrite[b];
        if ((da == -1) != (db == -1)) return da != -1; // survivors last
        if (da != db) return da < db;
        return a < b;
    });
    for (int id : order) cout << id << "\n";
    return 0;
}
