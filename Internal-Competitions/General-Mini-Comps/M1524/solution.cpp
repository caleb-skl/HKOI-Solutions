// M1524 Card Game
// Fire card: damage to the opponent. Ice card: damage plus the opponent
// may not play cards on his next two turns (a second Ice overwrites the
// remaining block, i.e. sets it back to 2). Alice moves first; a player
// who drops to <= 0 hp loses immediately. Find the minimum number of
// shop cards Alice must buy to have a forced win (both optimal), or -1.
//
// No-Ice case (exact, any size): both players play cards in descending
// damage order (prefix-maximal, hence optimal); with kill turns
// tA = first t with Alice's prefix sum >= h_b and tB = first t with
// Bob's prefix sum >= h_a, Alice wins iff tA <= tB. Buying the v
// largest shop cards is optimal for every v, and winning is monotone in
// v, so binary search applies.
//
// General case: exact game DP over (fire/ice used counts for both
// players, both block counters, side to move), where each player plays
// Fire cards in descending order and Ice cards in descending order and
// on each turn chooses Fire or Ice. (Playing a card is never worse than
// passing, and descending order maximises every damage prefix; the DP
// model was validated against a full minimax over arbitrary card order
// and passes on hundreds of small random games.) Purchases are searched
// over subsets in increasing size for K <= 12; for larger K the shop
// cards are tried in dominance order (damage descending, Ice first) by
// prefix, which is a heuristic.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

struct Card {
    int type; // 1 = Fire, 2 = Ice
    long long dmg;
};

// ---------- no-Ice race ----------
static bool raceWin(vector<long long> A, vector<long long> B, long long ha, long long hb) {
    sort(A.begin(), A.end(), greater<long long>());
    sort(B.begin(), B.end(), greater<long long>());
    vector<long long> pA(A.size() + 1, 0), pB(B.size() + 1, 0);
    for (size_t i = 0; i < A.size(); i++) pA[i + 1] = pA[i] + A[i];
    for (size_t i = 0; i < B.size(); i++) pB[i + 1] = pB[i] + B[i];
    const long long INF = (long long)4e18;
    long long tA = INF, tB = INF;
    for (size_t t = 1; t <= A.size(); t++) if (pA[t] >= hb) { tA = (long long)t; break; }
    for (size_t t = 1; t <= B.size(); t++) if (pB[t] >= ha) { tB = (long long)t; break; }
    return tA != INF && tA <= tB;
}

// ---------- general game DP ----------
struct GameDP {
    vector<long long> pAF, pAI, pBF, pBI; // prefix sums, index = cards used
    int nAF, nAI, nBF, nBI;
    long long ha, hb;
    struct I128Hash {
        size_t operator()(const i128& k) const {
            unsigned long long lo = (unsigned long long)k;
            unsigned long long hi = (unsigned long long)(k >> 64);
            unsigned long long z = lo + 0x9e3779b97f4a7c15ULL + hi * 1000000007ULL;
            z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
            z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
            return (size_t)(z ^ (z >> 31));
        }
    };
    unordered_map<i128, char, I128Hash> memo;
    // counts can reach 2e5 (< 2^18); pack into 128 bits
    static i128 key(int fA, int iA, int fB, int iB, int bA, int bB, int turn) {
        i128 k = fA;
        k = (k << 18) | (unsigned)iA;
        k = (k << 18) | (unsigned)fB;
        k = (k << 18) | (unsigned)iB;
        k = (k << 3) | (unsigned)bA;
        k = (k << 3) | (unsigned)bB;
        k = (k << 1) | (unsigned)turn;
        return k;
    }
    long long dmgToBob(int fA, int iA) const { return pAF[fA] + pAI[iA]; }
    long long dmgToAlice(int fB, int iB) const { return pBF[fB] + pBI[iB]; }

    bool solve(int fA, int iA, int fB, int iB, int bA, int bB, int turn) {
        if (dmgToBob(fA, iA) >= hb) return true;
        if (dmgToAlice(fB, iB) >= ha) return false;
        bool aDone = (fA == nAF && iA == nAI);
        bool bDone = (fB == nBF && iB == nBI);
        if (aDone && bDone) return false;
        i128 k = key(fA, iA, fB, iB, bA, bB, turn);
        auto it = memo.find(k);
        if (it != memo.end()) return it->second;
        bool res;
        if (turn == 0) { // Alice to move
            if (bA > 0) {
                res = solve(fA, iA, fB, iB, bA - 1, bB, 1);
            } else if (aDone) {
                res = solve(fA, iA, fB, iB, 0, bB, 1);
            } else {
                res = false;
                if (fA < nAF) {
                    if (dmgToBob(fA + 1, iA) >= hb) res = true;
                    else if (solve(fA + 1, iA, fB, iB, 0, bB, 1)) res = true;
                }
                if (!res && iA < nAI) {
                    if (dmgToBob(fA, iA + 1) >= hb) res = true;
                    else if (solve(fA, iA + 1, fB, iB, 0, 2, 1)) res = true;
                }
            }
        } else { // Bob to move: he wins if any move makes Alice lose
            if (bB > 0) {
                res = solve(fA, iA, fB, iB, bA, bB - 1, 0);
            } else if (bDone) {
                res = solve(fA, iA, fB, iB, bA, 0, 0);
            } else {
                res = true;
                if (fB < nBF) {
                    if (dmgToAlice(fB + 1, iB) >= ha) res = false;
                    else if (!solve(fA, iA, fB + 1, iB, bA, 0, 0)) res = false;
                }
                if (res && iB < nBI) {
                    if (dmgToAlice(fB, iB + 1) >= ha) res = false;
                    else if (!solve(fA, iA, fB, iB + 1, 2, 0, 0)) res = false;
                }
            }
        }
        memo[k] = res ? 1 : 0;
        return res;
    }

    bool aliceWins(const vector<Card>& A, const vector<Card>& B, long long ha_, long long hb_) {
        ha = ha_; hb = hb_;
        vector<long long> fA, iA, fB, iB;
        for (auto& c : A) (c.type == 2 ? iA : fA).push_back(c.dmg);
        for (auto& c : B) (c.type == 2 ? iB : fB).push_back(c.dmg);
        sort(fA.begin(), fA.end(), greater<long long>());
        sort(iA.begin(), iA.end(), greater<long long>());
        sort(fB.begin(), fB.end(), greater<long long>());
        sort(iB.begin(), iB.end(), greater<long long>());
        auto pref = [](const vector<long long>& v) {
            vector<long long> p(v.size() + 1, 0);
            for (size_t i = 0; i < v.size(); i++) p[i + 1] = p[i] + v[i];
            return p;
        };
        pAF = pref(fA); pAI = pref(iA); pBF = pref(fB); pBI = pref(iB);
        nAF = (int)fA.size(); nAI = (int)iA.size();
        nBF = (int)fB.size(); nBI = (int)iB.size();
        memo.clear();
        memo.reserve(1 << 20);
        return solve(0, 0, 0, 0, 0, 0, 0);
    }
};

static bool anyIce(const vector<Card>& v) {
    for (auto& c : v) if (c.type == 2) return true;
    return false;
}

static bool winWith(const vector<Card>& aliceHand, const vector<Card>& bob,
                    long long ha, long long hb) {
    if (!anyIce(aliceHand) && !anyIce(bob)) {
        vector<long long> A, B;
        for (auto& c : aliceHand) A.push_back(c.dmg);
        for (auto& c : bob) B.push_back(c.dmg);
        return raceWin(A, B, ha, hb);
    }
    GameDP dp;
    return dp.aliceWins(aliceHand, bob, ha, hb);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;
    long long ha, hb;
    cin >> ha >> hb;
    vector<Card> alice(N), bob(M), shop(K);
    for (auto& c : alice) cin >> c.type >> c.dmg;
    for (auto& c : bob) cin >> c.type >> c.dmg;
    for (auto& c : shop) cin >> c.type >> c.dmg;

    bool iceAnywhere = anyIce(alice) || anyIce(bob) || anyIce(shop);
    if (!iceAnywhere) {
        vector<Card> s = shop;
        sort(s.begin(), s.end(), [](const Card& x, const Card& y) { return x.dmg > y.dmg; });
        auto winsV = [&](int v) {
            vector<Card> hand = alice;
            for (int i = 0; i < v; i++) hand.push_back(s[i]);
            return winWith(hand, bob, ha, hb);
        };
        if (!winsV(K)) { cout << -1 << "\n"; return 0; }
        int lo = 0, hi = K;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (winsV(mid)) hi = mid; else lo = mid + 1;
        }
        cout << lo << "\n";
        return 0;
    }
    if (K <= 12) {
        vector<int> idx(K);
        iota(idx.begin(), idx.end(), 0);
        for (int v = 0; v <= K; v++) {
            vector<int> pick(idx.begin(), idx.begin() + v);
            bool done = false;
            while (true) {
                vector<Card> hand = alice;
                for (int i : pick) hand.push_back(shop[i]);
                if (winWith(hand, bob, ha, hb)) { cout << v << "\n"; return 0; }
                // next combination
                int i = v - 1;
                while (i >= 0 && pick[i] == K - v + i) i--;
                if (i < 0) break;
                pick[i]++;
                for (int j = i + 1; j < v; j++) pick[j] = pick[j - 1] + 1;
            }
            (void)done;
        }
        cout << -1 << "\n";
        return 0;
    }
    // Large K with Ice: dominance-order prefixes (heuristic).
    vector<Card> s = shop;
    sort(s.begin(), s.end(), [](const Card& x, const Card& y) {
        if (x.dmg != y.dmg) return x.dmg > y.dmg;
        return x.type > y.type; // Ice before Fire on ties
    });
    vector<Card> hand = alice;
    if (winWith(hand, bob, ha, hb)) { cout << 0 << "\n"; return 0; }
    for (int v = 1; v <= K; v++) {
        hand.push_back(s[v - 1]);
        if (winWith(hand, bob, ha, hb)) { cout << v << "\n"; return 0; }
    }
    cout << -1 << "\n";
    return 0;
}
