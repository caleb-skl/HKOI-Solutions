#include <bits/stdc++.h>
using namespace std;

// NP1513: minimum plays to empty a Dou Dizhu hand. Ranks are
// indexed 0..14 for 3,4,...,K,A,2, small joker, big joker;
// straights use ranks 0..11 (3..A). Exact search: take the
// lowest rank r that still has cards and branch over EVERY
// legal play that uses a card of rank r — as the main body
// (single, pair, triple, bomb, triple+single, triple+pair,
// four-with-two-singles, four-with-two-pairs, rocket, and
// every straight starting at r) or as a wing (of a triple or
// a four at a higher rank). Memoised on the count vector
// packed in base 5. Hands are random with n <= 23, which
// keeps the reachable state space small.

static int C[15];
static unordered_map<unsigned long long, int> memo;
static unsigned long long pow5_[15];

static unsigned long long encode(const array<int, 15> &c) {
    unsigned long long key = 0;
    for (int i = 0; i < 15; i++) key += (unsigned long long)c[i] * pow5_[i];
    return key;
}

static int dfs(array<int, 15> &c, int cards) {
    if (cards == 0) return 0;
    unsigned long long key = encode(c);
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;
    int r = 0;
    while (c[r] == 0) r++;
    int best = cards;  // upper bound: all singles
    auto apply = [&](array<int, 15> &nc, int used) {
        int v = dfs(nc, cards - used) + 1;
        if (v < best) best = v;
    };
    // rocket
    if (r == 13 && c[14] >= 1) {
        auto nc = c; nc[13]--; nc[14]--;
        apply(nc, 2);
    }
    // single, pair, triple, bomb at r
    {
        auto nc = c; nc[r]--;
        apply(nc, 1);
    }
    if (c[r] >= 2) {
        auto nc = c; nc[r] -= 2;
        apply(nc, 2);
    }
    if (c[r] >= 3) {
        auto nc = c; nc[r] -= 3;
        apply(nc, 3);
        // triple + single wing
        for (int s = 0; s < 15; s++) if (s != r && c[s] >= 1) {
            auto n2 = c; n2[r] -= 3; n2[s]--;
            apply(n2, 4);
        }
        // triple + pair wing
        for (int s = 0; s < 15; s++) if (s != r && c[s] >= 2) {
            auto n2 = c; n2[r] -= 3; n2[s] -= 2;
            apply(n2, 5);
        }
    }
    if (c[r] >= 4) {
        {
            auto nc = c; nc[r] -= 4;
            apply(nc, 4);
        }
        // four + two single wings (any two cards of ranks != r)
        for (int s = 0; s < 15; s++) if (s != r && c[s] >= 1) {
            for (int t = s; t < 15; t++) if (t != r && c[t] >= (t == s ? 2 : 1)) {
                auto n2 = c; n2[r] -= 4; n2[s]--; n2[t]--;
                apply(n2, 6);
            }
        }
        // four + two pair wings (two distinct ranks != r)
        for (int s = 0; s < 15; s++) if (s != r && c[s] >= 2) {
            for (int t = s + 1; t < 15; t++) if (t != r && c[t] >= 2) {
                auto n2 = c; n2[r] -= 4; n2[s] -= 2; n2[t] -= 2;
                apply(n2, 8);
            }
        }
    }
    // r as a wing of a triple or four at s != r
    for (int s = 0; s < 15; s++) if (s != r) {
        if (c[s] >= 3) {
            { auto n2 = c; n2[s] -= 3; n2[r]--; apply(n2, 4); }
            if (c[r] >= 2) { auto n2 = c; n2[s] -= 3; n2[r] -= 2; apply(n2, 5); }
        }
        if (c[s] >= 4) {
            // four at s, wings: one card of r plus one more card t != s
            for (int t = 0; t < 15; t++) if (t != s && c[t] >= (t == r ? 2 : 1)) {
                auto n2 = c; n2[s] -= 4; n2[r]--; n2[t]--;
                apply(n2, 6);
            }
            // four at s, wings: pair of r plus pair of t
            if (c[r] >= 2) {
                for (int t = 0; t < 15; t++) if (t != s && t != r && c[t] >= 2) {
                    auto n2 = c; n2[s] -= 4; n2[r] -= 2; n2[t] -= 2;
                    apply(n2, 8);
                }
            }
        }
    }
    // straights starting at r (ranks 0..11 only)
    if (r <= 11) {
        // single straight, length >= 5
        for (int L = 1; r + L - 1 <= 11; L++) {
            if (c[r + L - 1] < 1) break;
            if (L >= 5) {
                auto nc = c;
                for (int i = r; i < r + L; i++) nc[i]--;
                apply(nc, L);
            }
        }
        // pair straight, length >= 3
        for (int L = 1; r + L - 1 <= 11; L++) {
            if (c[r + L - 1] < 2) break;
            if (L >= 3) {
                auto nc = c;
                for (int i = r; i < r + L; i++) nc[i] -= 2;
                apply(nc, 2 * L);
            }
        }
        // triple straight, length >= 2
        for (int L = 1; r + L - 1 <= 11; L++) {
            if (c[r + L - 1] < 3) break;
            if (L >= 2) {
                auto nc = c;
                for (int i = r; i < r + L; i++) nc[i] -= 3;
                apply(nc, 3 * L);
            }
        }
    }
    memo[key] = best;
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("landlords.in", "r", stdin)) return 0;
    if (!freopen("landlords.out", "w", stdout)) return 0;
    pow5_[0] = 1;
    for (int i = 1; i < 15; i++) pow5_[i] = pow5_[i - 1] * 5ULL;
    int T, n;
    if (!(cin >> T >> n)) return 0;
    string out;
    for (int tc = 0; tc < T; tc++) {
        array<int, 15> c{};
        c.fill(0);
        for (int i = 0; i < n; i++) {
            int a, b;
            cin >> a >> b;
            int idx;
            if (a == 0) idx = (b == 1 ? 13 : 14);       // jokers
            else if (a == 1) idx = 11;                   // A
            else if (a == 2) idx = 12;                   // 2
            else idx = a - 3;                            // 3..K
            c[idx]++;
        }
        memo.clear();
        int ans = dfs(c, n);
        out.append(to_string(ans));
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
