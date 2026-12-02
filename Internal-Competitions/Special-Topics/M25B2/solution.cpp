// M25B2 Lockpicking
// Function task: construct a keycard (a finite automaton B, T
// with initial state j0) that opens the given lock from ANY
// initial lock state, i.e. the interaction accumulates fewer
// than K = N errors over 10^7 steps.
// Construction: subset (belief) construction. A card state
// represents the set Bel of lock states the lock could
// currently be in, over all initial states and all
// observations consistent with the play so far. The card
// outputs the majority bit of A over Bel. On observing bit a
// the belief becomes { S[i][b] : i in Bel, A[i] = a }.
// If the output is wrong, every state counted in the
// majority is eliminated, so the belief at least halves:
// the total number of errors is at most log2(N) + 1 <= 8,
// far below K. Once the belief is a singleton the card
// mirrors the lock exactly and no more errors occur.
// The reachable beliefs are few (about 2N on random locks),
// well under the M <= 50000 limit.
#include <bits/stdc++.h>
using namespace std;

void define_states(int M, vector<int> B, vector<vector<int>> T, int j0);

void construct_card(int N, vector<int> A, vector<vector<int>> S) {
    using Bel = vector<int>;  // sorted list of states
    map<Bel, int> id;
    vector<Bel> bels;
    vector<int> cardB;
    vector<array<int, 2>> cardT;
    Bel start;
    for (int i = 0; i < N; i++) start.push_back(i);
    id[start] = 0;
    bels.push_back(start);
    for (size_t head = 0; head < bels.size(); head++) {
        Bel bel = bels[head];
        int cnt1 = 0;
        for (int i : bel) cnt1 += A[i];
        int b = (2 * cnt1 >= (int)bel.size()) ? 1 : 0;
        cardB.push_back(b);
        array<int, 2> tr;
        for (int a = 0; a <= 1; a++) {
            Bel nxt;
            for (int i : bel) if (A[i] == a) nxt.push_back(S[i][b]);
            sort(nxt.begin(), nxt.end());
            nxt.erase(unique(nxt.begin(), nxt.end()), nxt.end());
            if (nxt.empty()) { tr[a] = (int)head; continue; }
            auto it = id.find(nxt);
            if (it == id.end()) {
                int nid = (int)bels.size();
                id[nxt] = nid;
                bels.push_back(nxt);
                tr[a] = nid;
            } else tr[a] = it->second;
        }
        cardT.push_back(tr);
    }
    int M = bels.size();
    vector<vector<int>> T(M, vector<int>(2));
    for (int j = 0; j < M; j++) { T[j][0] = cardT[j][0]; T[j][1] = cardT[j][1]; }
    define_states(M, cardB, T, 0);
}
