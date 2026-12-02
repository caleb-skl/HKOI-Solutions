// M1623 Bishop Puzzle
// A bishop attacks its two diagonals; a placement attacks the
// union of its bishops' diagonals.  Any nonempty placement
// attacks at least N squares (a single bishop's diagonals
// already have >= N squares), so 1 <= K < N is impossible
// (K = 3 is also impossible for N = 2).  Constructions use
// bishops on one or two diagonals d1 = x - y:
//  - bishops only on d1 = 1 (each with an odd d2 = x + y):
//    attacked = (N - 1) + sum of (len2(s) - 1) over the chosen
//    odd s, giving every K in [N, N^2/2];
//  - bishops on d1 in {0, 1}: attacked = (2N - 1) + the same
//    kind of sum over chosen odd and even s, giving every K
//    in [2N, N^2].
// Subset sums are found by DP (sums <= N^2 <= 10^4).
#include <bits/stdc++.h>
using namespace std;

int len2(int N, int s) { return N - abs(s - (N - 1)); }

// subset-sum with reconstruction; items are (contribution, s).
// Returns chosen s values, or empty vector if sum unreachable
// (sum == 0 returns the empty set legitimately).
vector<int> subsetSum(const vector<pair<int, int>>& items, int target) {
    vector<int> dp(target + 1, -2), pre(target + 1, -1), used(target + 1, -1);
    dp[0] = -1;
    for (int idx = 0; idx < (int)items.size(); idx++) {
        int c = items[idx].first;
        for (int s = target - c; s >= 0; s--) {
            if (dp[s] != -2 && dp[s + c] == -2) {
                dp[s + c] = idx; pre[s + c] = s; used[s + c] = idx;
            }
        }
    }
    if (target > 0 && dp[target] == -2) return {};
    vector<int> out;
    for (int s = target; s > 0; ) {
        int idx = used[s];
        out.push_back(items[idx].second);
        s = pre[s];
    }
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<string> board(N, string(N, 'X'));
    auto finish = [&]() {
        for (auto& row : board) cout << row << "\n";
        return 0;
    };
    if (K == 0) return finish();
    if (K < N || K > N * N || (N == 2 && K == 3)) {
        cout << "No solution\n";
        return 0;
    }
    vector<pair<int, int>> oddItems, evenItems;
    for (int s = 1; s <= 2 * N - 3; s += 2) oddItems.push_back({len2(N, s) - 1, s});
    for (int s = 0; s <= 2 * N - 2; s += 2) evenItems.push_back({len2(N, s) - 1, s});
    auto placeOdd = [&](int s) {
        int x = (s + 1) / 2, y = (s - 1) / 2; // d1 = 1, d2 = s
        board[x][y] = 'B';
    };
    auto placeEven = [&](int s) {
        int x = s / 2, y = s / 2; // d1 = 0, d2 = s
        board[x][y] = 'B';
    };
    if (K <= N * N / 2) {
        int T = K - (N - 1);
        auto chosen = subsetSum(oddItems, T);
        for (int s : chosen) placeOdd(s);
    } else {
        int T = K - (2 * N - 1);
        int Sodd = 0, Seven = 0;
        for (auto& it : oddItems) Sodd += it.first;
        for (auto& it : evenItems) Seven += it.first;
        int o = min(T, Sodd);
        // find a split o + e = T with o >= 1 achievable by odd, e by even
        vector<char> oddOK(T + 2, 0), evenOK(T + 2, 0);
        {
            vector<char> dp(T + 1, 0); dp[0] = 1;
            for (auto& it : oddItems) for (int s = T - it.first; s >= 0; s--) dp[s + it.first] = dp[s + it.first] | dp[s];
            for (int s = 0; s <= T; s++) oddOK[s] = dp[s];
        }
        {
            vector<char> dp(T + 1, 0); dp[0] = 1;
            for (auto& it : evenItems) for (int s = T - it.first; s >= 0; s--) dp[s + it.first] = dp[s + it.first] | dp[s];
            for (int s = 0; s <= T; s++) evenOK[s] = dp[s];
        }
        o = -1;
        for (int cand = max(1, T - Seven); cand <= min(T, Sodd); cand++)
            if (oddOK[cand] && evenOK[T - cand]) { o = cand; break; }
        auto chosenOdd = subsetSum(oddItems, o);
        auto chosenEven = subsetSum(evenItems, T - o);
        for (int s : chosenOdd) placeOdd(s);
        if (chosenEven.empty()) placeEven(0); // d1 = 0 must be covered; s = 0 contributes 0
        for (int s : chosenEven) placeEven(s);
    }
    return finish();
}
