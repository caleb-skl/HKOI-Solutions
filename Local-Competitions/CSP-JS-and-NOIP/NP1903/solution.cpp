// NP1903 - Souvenir
// Wealth is fully liquid at each day's prices (buy and sell prices are
// equal and same-day resale is allowed), so only the portfolio held
// overnight matters. With c coins at the end of day i, the best cash
// at the end of day i+1 is c + max_{x <= c} (g[x] - x), where g[x] is
// the maximum day-(i+1) value of items bought on day i with total cost
// at most x -- an unbounded knapsack (cost = day-i price, value =
// day-(i+1) price). Coins in hand never exceed 10000 (guaranteed), so
// the knapsack capacity is capped at 10000. On day T everything is
// sold, which the last transition already accounts for.
#include <bits/stdc++.h>
using namespace std;

int main() {
    if (!freopen("souvenir.in", "r", stdin)) return 0;
    if (!freopen("souvenir.out", "w", stdout)) return 0;

    int T, N, M;
    if (!(cin >> T >> N >> M)) return 0;
    vector<vector<int>> P(T, vector<int>(N));
    for (int i = 0; i < T; i++)
        for (int j = 0; j < N; j++) cin >> P[i][j];

    const int CAP = 10000;
    int cash = M;
    vector<int> g(CAP + 1), best(CAP + 1);
    for (int day = 0; day + 1 < T; day++) {
        // Unbounded knapsack: g[x] = max next-day value with cost <= x.
        fill(g.begin(), g.end(), 0);
        for (int x = 0; x <= CAP; x++) {
            if (x > 0) g[x] = max(g[x], g[x - 1]);
            for (int j = 0; j < N; j++) {
                int c = P[day][j];
                if (c <= x) g[x] = max(g[x], g[x - c] + P[day + 1][j]);
            }
        }
        int run = 0;
        for (int x = 0; x <= CAP; x++) {
            run = max(run, g[x] - x);
            best[x] = run; // max profit with purchase cost <= x
        }
        cash = cash + best[min(cash, CAP)];
        if (cash > CAP) cash = CAP; // guaranteed not to bind on real data
    }
    cout << cash << "\n";
    return 0;
}
