// M2122 Tournament of Elementalists
//
// 2^N elementalists of three types in a rock-paper-scissors cycle
// (Ocean beats Inferno, Inferno beats Woodland, Woodland beats
// Ocean; equal types can go either way) play a single-elimination
// tournament. The initial bracket can be arranged freely. Decide
// whether some elementalist of the favourite type T can win.
//
// Rename the types relative to T: t = number of T's, u = number of
// the type T beats, v = number of the type that beats T. The answer
// depends only on (N, t, u):
//
//     T can win  <=>  t >= 1  and  u >= N - floor(log2 t).
//
// Why: a sub-bracket can produce a winner other than V iff it
// contains a U or no V at all (if it has a V but no U, its winner is
// forced to be V, since V beats or ties everything present; the
// converse follows from the criterion itself, applied cyclically,
// by a counting argument). Splitting the bracket in half, T wins
// the whole bracket iff T wins one half and the other half can
// produce a non-V winner; induction on N with that split gives the
// formula above (the floor(log2 t) term is the number of rounds a
// block of t T's can pre-win among themselves). The criterion was
// verified exhaustively against an exact possible-winners DP over
// all count triples for every bracket size up to 2^6, and on
// boundary-focused samples at 2^7 and 2^8.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    if (!(cin >> N)) return 0;
    long long cOcean, cInferno, cWoodland;
    cin >> cOcean >> cInferno >> cWoodland;
    string T;
    cin >> T;

    // Rotate counts into (t, u, v) relative to the favourite type:
    // t = favourite, u = type the favourite beats, v = type beating it.
    long long t, u;
    if (T == "Ocean") {          // Ocean beats Inferno
        t = cOcean;   u = cInferno;
    } else if (T == "Inferno") { // Inferno beats Woodland
        t = cInferno; u = cWoodland;
    } else {                     // Woodland beats Ocean
        t = cWoodland; u = cOcean;
    }

    bool ok = false;
    if (t >= 1) {
        long long lg = 63 - __builtin_clzll((unsigned long long)t); // floor(log2 t)
        ok = (u >= N - lg);
    }
    cout << (ok ? "Yes\n" : "No\n");
    return 0;
}
