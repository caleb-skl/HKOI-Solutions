// M0641 Air Tickets
// State = (current city, how many itinerary cities have been
// visited).  Buying a ticket whose route starts at the current
// city and riding it step by step visits every itinerary city
// met along the route (in order); you may stop after any leg,
// reaching a new state at the price of the ticket.  Dijkstra
// over at most 100 x 10 states gives the minimum cost, and
// parent pointers reconstruct one optimal ticket sequence
// (the task is special-judged: any optimal sequence is
// accepted; the trip is guaranteed possible).
#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T, S;
    if (!(cin >> T >> S)) return 0;
    vector<int> price(T + 1);
    vector<vector<int>> route(T + 1);
    for (int t = 1; t <= T; t++) {
        int K;
        cin >> price[t] >> K;
        route[t].resize(K);
        for (int i = 0; i < K; i++) cin >> route[t][i];
    }
    int L;
    cin >> L;
    vector<int> itin(L);
    for (int i = 0; i < L; i++) cin >> itin[i];
    // dist[city][visited]
    vector<vector<int>> dist(S + 1, vector<int>(L, INF));
    struct Par { int city, vis, ticket; };
    vector<vector<Par>> par(S + 1, vector<Par>(L, {-1, -1, -1}));
    using Node = tuple<int, int, int>; // (cost, city, vis)
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    dist[itin[0]][0] = 0;
    pq.push({0, itin[0], 0});
    int goalCity = -1;
    while (!pq.empty()) {
        auto [d, c, v] = pq.top(); pq.pop();
        if (d != dist[c][v]) continue;
        if (v == L - 1) { goalCity = c; break; }
        for (int t = 1; t <= T; t++) {
            if (route[t][0] != c) continue;
            int vv = v;
            for (size_t s = 1; s < route[t].size(); s++) {
                int nc = route[t][s];
                if (vv + 1 < L && nc == itin[vv + 1]) vv++;
                if (dist[nc][vv] > d + price[t]) {
                    dist[nc][vv] = d + price[t];
                    par[nc][vv] = {c, v, t};
                    pq.push({dist[nc][vv], nc, vv});
                }
                if (vv == L - 1) break;
            }
        }
    }
    cout << dist[goalCity][L - 1] << "\n";
    vector<int> seq;
    int c = goalCity, v = L - 1;
    while (!(c == itin[0] && v == 0)) {
        Par p = par[c][v];
        seq.push_back(p.ticket);
        c = p.city;
        v = p.vis;
    }
    reverse(seq.begin(), seq.end());
    for (size_t i = 0; i < seq.size(); i++) {
        if (i) cout << ' ';
        cout << seq[i];
    }
    cout << "\n";
    return 0;
}
