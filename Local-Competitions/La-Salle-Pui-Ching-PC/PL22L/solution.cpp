// PL22L - Linear Game
// The battle is a queue fight: A front (rightmost surviving A player)
// vs B front (leftmost surviving B player); the loser is eliminated
// and the winner meets the next opponent. A draw (equal moves) may go
// either way. At a draw, letting your own team win is weakly dominant
// for wiping out the opposing team, so:
//   - A can wipe out B iff A does so in the simulation where A wins
//     every draw, and that simulation also maximises A's surviving
//     front i*: A's possible survivors are exactly players 1..i*.
//   - Symmetrically for B with B winning every draw (front j*:
//     possible survivors j*..N+M).
// Each simulation eliminates one player per battle: O(N + M).
// (Validated against exhaustive draw-outcome BFS on 3000 random
// small cases.)
#include <bits/stdc++.h>
using namespace std;

// 1 if a beats b, -1 if b beats a, 0 draw. R beats S, S beats P, P beats R.
int outcome(char a, char b) {
    if (a == b) return 0;
    if ((a == 'R' && b == 'S') || (a == 'S' && b == 'P') || (a == 'P' && b == 'R'))
        return 1;
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    string s;
    if (!(cin >> N >> M)) return 0;
    if (!(cin >> s)) return 0;
    int L = N + M; // players 1..L; A = 1..N (front N), B = N+1..L (front N+1)

    auto simulate = [&](bool aFavoured, int &outI, int &outJ) {
        int i = N, j = N + 1;
        while (i >= 1 && j <= L) {
            int o = outcome(s[i - 1], s[j - 1]);
            if (o == 1 || (o == 0 && aFavoured)) ++j; // A front wins
            else --i;                                 // B front wins
        }
        outI = i; outJ = j;
    };

    int i1, j1, i2, j2;
    simulate(true, i1, j1);   // A wins all draws
    simulate(false, i2, j2);  // B wins all draws
    long long ans = 0;
    if (j1 == L + 1) ans += i1;          // B wiped: A players 1..i1 can survive
    if (i2 == 0) ans += (L - j2 + 1);    // A wiped: B players j2..L can survive
    cout << ans << "\n";
    return 0;
}
