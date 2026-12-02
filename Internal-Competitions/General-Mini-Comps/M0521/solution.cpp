// M0521 Big Two
// Power index of a five-card hand.  Criteria: Straight = 1,
// Flush = 2, Full House = 3, Four of a kind = 4, Straight
// Flush = 5, Nothing = 0.  The statement adds: "If a hand
// meets more than one of the above criteria, its power index
// is 5" -- implemented literally.  In practice the rule can
// only ever fire on a Straight Flush: a Flush has five
// distinct ranks (one card per rank in a suit), so it can
// never coincide with a Full House or Four of a kind.
// Straights are five distinct ranks in a run, A low in
// A2345 and A high in TJQKA.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<int> rank(5);
    vector<char> suit(5);
    string card;
    for (int i = 0; i < 5; i++) {
        if (!(cin >> card)) return 0;
        char r = card[0];
        suit[i] = card[1];
        if (r >= '2' && r <= '9') rank[i] = r - '0';
        else if (r == 'A') rank[i] = 1;
        else if (r == 'T') rank[i] = 10;
        else if (r == 'J') rank[i] = 11;
        else if (r == 'Q') rank[i] = 12;
        else if (r == 'K') rank[i] = 13;
    }
    bool flush = true;
    for (int i = 1; i < 5; i++) if (suit[i] != suit[0]) flush = false;
    vector<int> cnt(14, 0);
    for (int r : rank) cnt[r]++;
    int distinct = 0, mx = 0;
    for (int c : cnt) { if (c) distinct++; mx = max(mx, c); }
    bool straight = false;
    if (distinct == 5) {
        int lo = 14, hi = 0;
        for (int r : rank) { lo = min(lo, r); hi = max(hi, r); }
        if (hi - lo == 4) straight = true;
        // TJQKA: ranks {1, 10, 11, 12, 13}
        if (cnt[1] && cnt[10] && cnt[11] && cnt[12] && cnt[13]) straight = true;
    }
    bool fullhouse = (mx == 3 && distinct == 2);
    bool four = (mx == 4);
    bool straightflush = straight && flush;
    int criteria = 0, single = 0;
    if (straight) { criteria++; single = 1; }
    if (flush) { criteria++; single = 2; }
    if (fullhouse) { criteria++; single = 3; }
    if (four) { criteria++; single = 4; }
    if (straightflush) { criteria++; single = 5; }
    int ans = (criteria >= 2) ? 5 : single;
    cout << ans << "\n";
    return 0;
}
