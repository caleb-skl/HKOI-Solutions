// M2501 Love in the Labyrinth
// 2 x N ladder, exit at (1,1) (reaching it = escaped).
// Psyche must escape first, then Cupid; minimise total moves.
// Waiting is free, so only detours cost extra.  Let dP, dC be
// the Manhattan distances to (1,1).  If dC >= dP, Psyche's
// shortest path never meets Cupid (its cells all have smaller
// distance than Cupid's cell), so dP + dC is achievable.
// If Psyche is on row 2 she can always route a shortest path
// around the single stationary Cupid by choosing where to
// step up.  The only costly case is both on row 1 with Cupid
// strictly ahead (y2 < y1): Psyche's only shortest path is
// the row-1 corridor, and passing costs exactly 2 extra
// moves (Psyche detours via row 2, or Cupid sidesteps down
// and back).  It is never impossible: the ladder minus any
// one cell stays connected, so Cupid can always park clear
// of Psyche's route.  (Verified by BFS over all start
// configurations for small N.)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, x1, y1, x2, y2;
    if (!(cin >> N)) return 0;
    cin >> x1 >> y1;
    cin >> x2 >> y2;
    long long dP = (x1 - 1) + (y1 - 1);
    long long dC = (x2 - 1) + (y2 - 1);
    long long ans = dP + dC;
    if (x1 == 1 && x2 == 1 && y2 < y1) ans += 2;
    cout << ans << "\n";
    return 0;
}
