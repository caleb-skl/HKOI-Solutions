// M1912 Visiting Museums (variant B — see README.md for the variant note)
//
// Choose a subset of museums and an order to visit them. If museum i is
// visited x-th (1-based), it contributes a_i - (x-1) * b_i. The total fee
// sum c_i must not exceed M. Maximise the total contribution; output the
// optimum value, the number of museums visited, and one optimal order.
//
// For a fixed set, sum a_i is constant, so we must minimise
// sum (x-1) * b_{pi(x)}. Swapping two adjacent museums p (position x) and
// q (position x+1) changes the total by b_p - b_q, so an optimal order
// sorts b descending. Hence sort all museums by b descending once (ties
// are interchangeable: swapping equal-b neighbours changes nothing), and
// every subset's optimal order is its relative order in this sequence.
//
// DP over the sorted sequence: dp[j][cost] = maximum total contribution
// of a selection of j museums with total fee exactly cost, where taking
// museum i as the (j+1)-th selected adds a_i - j * b_i. This is a 0/1
// knapsack over (count, fee); the answer is max dp[j][cost] over
// j >= 1, cost <= M. A take-decision bitset over (item, j, cost)
// (500 * 501 * 501 bits ~ 16 MB) records the choices for reconstruction.
//
// Complexity: O(N^2 * M) time (~1.25e8 transitions), O(N * M + N^3 / 8)
// memory. All values fit in int64.

#include <bits/stdc++.h>
using namespace std;

struct Item {
    long long a, b;
    int c;
    int idx; // 1-based original index
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<Item> it(N);
    for (int i = 0; i < N; ++i) {
        cin >> it[i].a >> it[i].b >> it[i].c;
        it[i].idx = i + 1;
    }
    sort(it.begin(), it.end(), [](const Item& x, const Item& y) {
        if (x.b != y.b) return x.b > y.b;
        return x.idx < y.idx;
    });

    const long long NEG = (long long)-4e18;
    vector<vector<long long>> dp(N + 1, vector<long long>(M + 1, NEG));
    dp[0][0] = 0;

    // take bitset: bit ((i * (N+1) + j) * (M+1) + cost) set iff the best
    // value of dp[j][cost] after processing items 0..i takes item i.
    size_t totalBits = (size_t)N * (N + 1) * (M + 1);
    vector<unsigned long long> take((totalBits + 63) / 64, 0);
    auto bitIdx = [&](int i, int j, int cost) -> size_t {
        return ((size_t)i * (N + 1) + j) * (M + 1) + cost;
    };
    auto setTake = [&](int i, int j, int cost) {
        size_t p = bitIdx(i, j, cost);
        take[p >> 6] |= 1ULL << (p & 63);
    };
    auto getTake = [&](int i, int j, int cost) -> bool {
        size_t p = bitIdx(i, j, cost);
        return (take[p >> 6] >> (p & 63)) & 1ULL;
    };

    for (int i = 0; i < N; ++i) {
        int ci = it[i].c;
        int jmax = min(i + 1, N);
        for (int j = jmax; j >= 1; --j) {
            long long add = it[i].a - (long long)(j - 1) * it[i].b;
            for (int cost = M; cost >= ci; --cost) {
                long long prev = dp[j - 1][cost - ci];
                if (prev == NEG) continue;
                long long cand = prev + add;
                if (cand > dp[j][cost]) {
                    dp[j][cost] = cand;
                    setTake(i, j, cost);
                }
            }
        }
    }

    long long best = NEG;
    int bestJ = 0, bestCost = 0;
    for (int j = 1; j <= N; ++j)
        for (int cost = 0; cost <= M; ++cost)
            if (dp[j][cost] > best) {
                best = dp[j][cost];
                bestJ = j;
                bestCost = cost;
            }

    // Reconstruct: walk items backwards; selected museums are met in
    // reverse visiting order, so collect and reverse at the end.
    vector<int> seq;
    int j = bestJ, cost = bestCost;
    for (int i = N - 1; i >= 0 && j > 0; --i) {
        if (getTake(i, j, cost)) {
            seq.push_back(it[i].idx);
            cost -= it[i].c;
            --j;
        }
    }
    reverse(seq.begin(), seq.end());

    cout << best << ' ' << seq.size() << "\n";
    for (size_t k = 0; k < seq.size(); ++k) {
        if (k) cout << ' ';
        cout << seq[k];
    }
    if (!seq.empty()) cout << "\n";
    return 0;
}
