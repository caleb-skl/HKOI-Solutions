// M0723 Frog
// Two frogs jump clockwise on a ring of length N: positions
// (a + c t) mod N and (b + d t) mod N.  Only the relative
// offset matters: r(t) = (D + E t) mod N with D = (a - b) mod N
// and E = (c - d) mod N.  The reachable offsets are exactly the
// residues congruent to D modulo g = gcd(E, N).  "Distance" is
// read as the shorter arc, min(r, N - r) (the statement never
// defines it; the sample rules out the clockwise a-to-b
// reading and is consistent with this one).  The closest
// reachable offset to 0 on the cycle gives the minimum
// distance: with delta = D mod g, D* = min(delta, g - delta)
// (or 0 when delta = 0).  The earliest time is the smallest
// t >= 0 with r(t) equal to a closest residue, from the linear
// congruence E t = (target - D) mod N solved via the inverse
// of E/g modulo N/g.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

static i64 egcd(i64 a, i64 b, i64& x, i64& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    i64 x1, y1;
    i64 g = egcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 N, a, b, c, d;
    if (!(cin >> N >> a >> b >> c >> d)) return 0;
    if (N == 1) {
        cout << "0 0\n";
        return 0;
    }
    i64 D = ((a - b) % N + N) % N;
    i64 E = ((c - d) % N + N) % N;
    i64 g = std::gcd(E, N);
    i64 delta = D % g;
    i64 Dstar = (delta == 0) ? 0 : min(delta, g - delta);
    // candidate target residues achieving Dstar
    i64 targets[2];
    int nt = 0;
    if (Dstar == 0) {
        targets[nt++] = 0; // delta == 0, so residue 0 is reachable
    } else {
        if (delta == Dstar) targets[nt++] = delta;            // small residue near 0
        if (g - delta == Dstar) targets[nt++] = N - (g - delta); // residue near N
    }
    i64 bestT = -1;
    i64 Ng = N / g, Eg = E / g;
    i64 x, y;
    egcd(Eg, Ng, x, y);
    i64 inv = ((x % Ng) + Ng) % Ng; // inverse of E/g modulo N/g (Ng = 1 -> 0)
    for (int i = 0; i < nt; i++) {
        i64 rhs = ((targets[i] - D) % N + N) % N;
        // E t = rhs (mod N); rhs is divisible by g for valid targets
        i64 t = (__int128)((rhs / g) % Ng) * inv % Ng;
        if (bestT == -1 || t < bestT) bestT = t;
    }
    cout << bestT << ' ' << Dstar << "\n";
    return 0;
}
