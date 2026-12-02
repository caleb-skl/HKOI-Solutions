// M0931 Cash Machine
// Bounded knapsack: with nk bills of denomination Dk for each
// of N types, find the largest amount <= cash that can be
// formed.  Binary splitting turns each bounded type into
// O(log nk) 0/1 items; cash <= 200,000 keeps the DP small.
// Input order: the first line is "cash N"; each bill line is
// "nk Dk" (count first, then denomination).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int cash, N;
    if (!(cin >> cash >> N)) return 0;
    vector<char> dp(cash + 1, 0);
    dp[0] = 1;
    for (int i = 0; i < N; i++) {
        int nk, Dk;
        cin >> nk >> Dk;
        int rest = nk;
        for (int p = 1; rest > 0; p <<= 1) {
            int take = min(p, rest);
            rest -= take;
            int w = take * Dk;
            for (int s = cash - w; s >= 0; s--)
                if (dp[s]) dp[s + w] = 1;
        }
    }
    int ans = cash;
    while (ans > 0 && !dp[ans]) ans--;
    cout << ans << "\n";
    return 0;
}
