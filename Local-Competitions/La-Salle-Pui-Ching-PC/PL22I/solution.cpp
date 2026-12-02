// PL22I - I want to buy games!
// Strategy (verified against brute force on 1400+ random small instances and
// against the dynamic marginal greedy on 200 more):
//   Process games in order of their initial marginal cost
//     key_i = P_i if i <= D (a discount day exists), else A_i.
//   Maintain the bought set S and its minimum cost incrementally.
//   For each game i (in that order), compute its current marginal cost
//     delta_i = minCost(S + i) - minCost(S) = A_i - gain_i,
//   where gain_i is the extra discount saving obtainable by inserting i into
//   the maximum-saving matching of S (a transversal matroid on days:
//   game i may use any day that is a multiple of i). Inserting i can:
//     - take a free day            -> gain = s_i          (s_i = A_i - P_i)
//     - displace a matched game j  -> gain = s_i - s_j    (j becomes full price)
//     - stay undiscounted          -> gain = 0
//   The best endpoint is found by an alternating BFS from i.
//   Buy i iff |S| < min(N, D) and cost + delta_i <= K.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, D;
    long long K;
    if (!(cin >> N >> K >> D)) return 0;
    vector<long long> A(N + 1), P(N + 1), S(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];
    for (int i = 1; i <= N; i++) cin >> P[i];
    for (int i = 1; i <= N; i++) S[i] = A[i] - P[i];

    vector<int> order(N);
    iota(order.begin(), order.end(), 1);
    sort(order.begin(), order.end(), [&](int x, int y) {
        long long kx = (x <= D ? P[x] : A[x]);
        long long ky = (y <= D ? P[y] : A[y]);
        if (kx != ky) return kx < ky;
        return x < y;
    });

    vector<int> dayGame(D + 1, 0);   // day -> matched game (0 = free)
    vector<int> gameDay(N + 1, 0);   // game -> matched day (0 = unmatched)
    vector<int> visDay(D + 1, 0), visGame(N + 1, 0);
    vector<int> parDay(D + 1, 0);    // day -> game we came from
    vector<int> parGame(N + 1, 0);   // game -> day we came from
    int visToken = 1;
    vector<int> q;
    q.reserve(N + D);

    long long cost = 0;
    long long bought = 0;
    long long cap = min<long long>(N, D);

    for (int idx = 0; idx < N && bought < cap; idx++) {
        int i = order[idx];
        // Alternating BFS from game i over the current matching.
        ++visToken;
        q.clear();
        q.push_back(i);
        visGame[i] = visToken;
        parGame[i] = -1;
        size_t qh = 0;
        int freeDay = -1;        // a reachable free day
        int bestGame = -1;       // reachable matched game with min saving
        while (qh < q.size() && freeDay < 0) {
            int u = q[qh++];
            for (int d = u; d <= D; d += u) {
                if (visDay[d] == visToken) continue;
                visDay[d] = visToken;
                parDay[d] = u;
                int g = dayGame[d];
                if (g == 0) { freeDay = d; break; }
                if (visGame[g] != visToken) {
                    visGame[g] = visToken;
                    parGame[g] = d;
                    if (bestGame < 0 || S[g] < S[bestGame]) bestGame = g;
                    q.push_back(g);
                }
            }
        }
        long long gain;
        int endDay = -1, endGame = -1; // endpoint: free day, or game to displace
        if (freeDay >= 0) {
            gain = S[i];
            endDay = freeDay;
        } else if (bestGame >= 0 && S[bestGame] < S[i]) {
            gain = S[i] - S[bestGame];
            endGame = bestGame;
        } else {
            gain = 0;
        }
        long long delta = A[i] - gain;
        if (cost + delta > K) continue; // skip this game, try the next
        // Apply the insertion.
        if (gain > 0) {
            // Walk the alternating path from the endpoint back to i,
            // flipping matched edges along the way.
            int d, g;
            if (endDay >= 0) { d = endDay; g = 0; }
            else { d = gameDay[endGame]; g = endGame; } // endGame loses its day
            // Path: i -...- d. Reconstruct using parents from the endpoint.
            // We walk from d back to i: day d was reached from game parDay[d];
            // that game takes day d; then move to the day that game was
            // reached from, etc.
            int curDay = d;
            while (true) {
                int gu = parDay[curDay];       // game that reached curDay
                int prevDay = (gu == i) ? -1 : parGame[gu]; // day gu was reached from
                dayGame[curDay] = gu;
                gameDay[gu] = curDay;
                if (gu == i) break;
                curDay = prevDay;
            }
            if (g != 0) gameDay[g] = 0; // displaced game becomes unmatched
        }
        cost += delta;
        ++bought;
    }

    cout << bought << "\n";
    return 0;
}
