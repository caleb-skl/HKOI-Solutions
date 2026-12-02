#include <bits/stdc++.h>
using namespace std;

int Flip(int I, int J);
void Answer(int I, int J, int X);

// Strategy: sweep a reference card r against every other unresolved
// card. Flip(r, x) returns min_P(A[r], A[x]), so in one sweep:
//   - every value easier than A[r] is returned exactly twice, by its
//     two cards -> those pairs are identified and Answered;
//   - A[r] itself is returned an odd number of times (its twin plus
//     every harder card);
//   - harder values are never returned.
// References are picked at random (fixed seed). If a sweep resolves
// nothing, r held the easiest remaining value; the next reference is
// then forced to be a card that returned A[r] (a harder card), whose
// sweep is guaranteed to resolve at least that pair.
void Solve(int T, int N) {
    vector<int> cards(2 * N);
    iota(cards.begin(), cards.end(), 0);
    vector<int> values(N);
    iota(values.begin(), values.end(), 0);
    mt19937 rng(20231130);
    int forceCard = -1;
    int pendingCard = -1, pendingVal = -1; // reference of a no-progress sweep and its deduced value
    while (!values.empty()) {
        if (cards.size() == 2) { // last pair: no sweep can see it twice
            Answer(cards[0], cards[1], values[0]);
            break;
        }
        int r;
        if (forceCard >= 0) { r = forceCard; forceCard = -1; }
        else if (cards.size() >= 8) {
            // Prelude: flip 3 cards pairwise (3 flips). For distinct
            // values the returns are {E, E, M}: E is the easiest of the
            // three and its card is the one common to the two E-returns;
            // sweeping with one of the other two biases the reference
            // harder, so the sweep resolves more. If the returns are
            // {u, u, v} with the u-card identified, the other two cards
            // are exactly the v-pair: Answer them at once.
            int c0 = cards[rng() % cards.size()], c1, c2;
            do { c1 = cards[rng() % cards.size()]; } while (c1 == c0);
            do { c2 = cards[rng() % cards.size()]; } while (c2 == c0 || c2 == c1);
            int e01 = Flip(c0, c1), e02 = Flip(c0, c2), e12 = Flip(c1, c2);
            r = c0;
            if (e01 == e02 && e02 == e12) {
                r = c0; // two of the three share this value; no info who
            } else if (e01 == e02) {
                r = (rng() % 2 == 0) ? c1 : c2; // c0 is the easiest
                if (e12 != e01 && e12 != e02) { /* distinct: fine */ }
            } else if (e01 == e12) {
                r = (rng() % 2 == 0) ? c0 : c2; // c1 is the easiest
            } else if (e02 == e12) {
                r = (rng() % 2 == 0) ? c0 : c1; // c2 is the easiest
            }
            // NOTE: the singleton return is NOT a pair signal - for
            // three distinct values the returns are also {E, E, M},
            // and the pair producing M holds two different values.
            // Only the easiest-card exclusion above is sound.
        }
        else r = cards[rng() % cards.size()];
        map<int, vector<int>> retBy;
        for (int x : cards) if (x != r) retBy[Flip(r, x)].push_back(x);
        int a = -1;
        for (auto& [v, xs] : retBy) if (xs.size() % 2 == 1) a = v;
        vector<int> resolvedVals, gone;
        for (auto& [v, xs] : retBy) if (xs.size() == 2 && v != a) {
            Answer(xs[0], xs[1], v);
            resolvedVals.push_back(v);
            gone.insert(gone.end(), xs.begin(), xs.end());
        }
        if (!resolvedVals.empty()) {
            sort(gone.begin(), gone.end());
            vector<int> nc, nv;
            for (int c : cards) if (!binary_search(gone.begin(), gone.end(), c)) nc.push_back(c);
            for (int v : values) if (find(resolvedVals.begin(), resolvedVals.end(), v) == resolvedVals.end()) nv.push_back(v);
            cards = nc; values = nv;
            pendingCard = -1;
        } else if (pendingCard >= 0 && pendingVal == a) {
            // two consecutive no-progress sweeps with the same deduced
            // value: the two references are exactly that value's pair
            // (the forced "harder" candidate was in fact the twin).
            Answer(pendingCard, r, a);
            vector<int> nc, nv;
            for (int c : cards) if (c != pendingCard && c != r) nc.push_back(c);
            for (int v : values) if (v != a) nv.push_back(v);
            cards = nc; values = nv;
            pendingCard = -1;
        } else {
            // no progress: r holds the easiest remaining value a. Force
            // the next reference to be a card that returned a (harder,
            // or the twin - handled by the branch above next sweep).
            pendingCard = r; pendingVal = a;
            auto it = retBy.find(a);
            if (it != retBy.end() && !it->second.empty()) forceCard = it->second.back();
        }
    }
}
