#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int64 N, A, B;
    if (!(cin >> N >> A >> B)) return 0;
    int64 X, Y;
    cin >> X >> Y;

    int64 Amoves = (N - X) + (Y - 1);   // Alice straights + Bob diagonals
    int64 Bmoves = (X - 1) + (N - Y);   // Alice diagonals + Bob straights
    int64 needShA = max<int64>(0, Amoves - A);
    int64 needShB = max<int64>(0, Bmoves - B);
    int64 M1 = min(N - X, Y - 1);       // capacity for A-type pairs (shared A + A rejoin pairs)
    int64 M2 = min(X - 1, N - Y);       // capacity for B-type pairs

    // Choose the last shared sign sk ('A' or 'B'). If Y > X the final gap is
    // positive (Alice behind), so the last shared sign must be A.
    vector<char> skTries;
    if (Y > X) skTries = {'A'};
    else skTries = {'A', 'B'};
    int64 sA = -1, sB = -1;
    char sk = 0;
    for (char cand : skTries) {
        int64 tA = max(needShA, cand == 'A' ? (int64)1 : (int64)0);
        int64 tB = max(needShB, cand == 'B' ? (int64)1 : (int64)0);
        int64 k = tA + tB;
        if (k < 1 || k > N / 2) continue;
        if (k - (cand == 'B' ? (int64)1 : (int64)0) > M1) continue;
        if (k - (cand == 'A' ? (int64)1 : (int64)0) > M2) continue;
        sA = tA; sB = tB; sk = cand;
        break;
    }
    if (sA < 0) {
        cout << "NO\n";
        return 0;
    }
    int64 k = sA + sB;
    // Shared sign sequence: sA A's and sB B's, last one is sk.
    vector<char> seq;
    for (int64 i = 0; i < sA - (sk == 'A' ? 1 : 0); i++) seq.push_back('A');
    for (int64 i = 0; i < sB - (sk == 'B' ? 1 : 0); i++) seq.push_back('B');
    seq.push_back(sk);

    vector<pair<int64,int64>> outA, outB;
    auto place = [&](char type, int64 r, int64 c) {
        if (type == 'A') outA.push_back({r, c});
        else outB.push_back({r, c});
    };
    int64 a = 1, b = 1; // positions at current row
    // Shared rows at 1, 3, ..., 2k-1 with one rejoin row between consecutive ones.
    for (int64 j = 0; j < k; j++) {
        int64 r = 2 * j + 1;
        char s = seq[j];
        place(s, r, a); // a == b at a shared row
        if (s == 'A') { b += 1; } else { a += 1; } // Alice straight/Bob diag, or Alice diag/Bob straight
        if (j + 1 < k) {
            int64 rr = r + 1;
            if (s == 'A') {
                // Alice behind at (a, a+1): rejoin = Alice diag (B) + Bob straight (B)
                place('B', rr, a);
                place('B', rr, b);
                a += 1; // both arrive at column b
            } else {
                // Bob behind at (b, b+1) i.e. Alice ahead: rejoin = Bob diag (A) + Alice straight (A)
                place('A', rr, b);
                place('A', rr, a);
                b += 1; // both arrive at column a
            }
        }
    }
    // Tail: rows 2k .. N-1, all split rows pairing the leftover moves.
    int64 pairsA = sB - (sk == 'B' ? 1 : 0); // rejoin pairs of type A (Alice S + Bob D)
    int64 pairsB = sA - (sk == 'A' ? 1 : 0); // rejoin pairs of type B (Alice D + Bob S)
    int64 alS = (N - X) - sA - pairsA;
    int64 alD = (X - 1) - sB - pairsB;
    int64 boD = (Y - 1) - sA - pairsA;
    int64 boS = (N - Y) - sB - pairsB;
    int64 L = N - 2 * k; // number of tail rows (rows 2k .. N-1); sign rows are < N
    // Tail rows are 2k, ..., N-1 -> count = N - 2k. (Row indices: after last shared
    // row 2k-1 and its split, current row is 2k.)
    int64 curRow = 2 * k;
    if (L > 0) {
        int64 t = min(alD, boD); // number of (D,D) pairs
        int64 pMinus = alD - t;  // (D,S) pairs, delta g = -1
        int64 pPlus = boD - t;   // (S,D) pairs, delta g = +1
        int64 nSS = L - pMinus - pPlus - t;
        // order: pairs moving g away from 0 first, then 0-pairs, then closing pairs
        int64 g = b - a; // +1 if last shared sign A, -1 if B
        struct Pr { char am, bm; };
        vector<Pr> order;
        auto pushN = [&](Pr pr, int64 n) { for (int64 i = 0; i < n; i++) order.push_back(pr); };
        if (g > 0) {
            pushN({'S', 'D'}, pPlus);
            pushN({'D', 'D'}, t);
            pushN({'S', 'S'}, nSS);
            pushN({'D', 'S'}, pMinus);
        } else {
            pushN({'D', 'S'}, pMinus);
            pushN({'D', 'D'}, t);
            pushN({'S', 'S'}, nSS);
            pushN({'S', 'D'}, pPlus);
        }
        for (auto& pr : order) {
            // Alice sign: straight -> A, diag -> B. Bob sign: diag -> A, straight -> B.
            place(pr.am == 'S' ? 'A' : 'B', curRow, a);
            place(pr.bm == 'D' ? 'A' : 'B', curRow, b);
            if (pr.am == 'D') a += 1;
            if (pr.bm == 'D') b += 1;
            curRow++;
        }
    }
    cout << "YES\n";
    cout << outA.size() << "\n";
    for (auto& pr : outA) cout << pr.first << ' ' << pr.second << "\n";
    cout << outB.size() << "\n";
    for (auto& pr : outB) cout << pr.first << ' ' << pr.second << "\n";
    return 0;
}
