// M26CD Dual Duel
// Output one fixed move string (length <= 5000) that lands
// on both hidden bosses for every placement (landing on a
// boss teleports you back to (0,0), even if it was already
// defeated).
//
// Construction (block argument): the string is a concatena-
// tion of blocks.  A block has property (S) if every suffix
// of it, executed from (0,0) with wall clamping, ends at
// (0,0) -- true whenever the block ends with the universal
// reset tail L^(N-1) D^(N-1) or D^(N-1) L^(N-1).  Property
// (S) makes the walker be at (0,0) at every block boundary
// no matter where the teleports hit.  Inside a block, the
// first run follows the block's own trajectory from (0,0),
// so it defeats whichever boss comes first in that block's
// first-visit order.  Hence blocks whose first-visit orders
// are mutual reverses defeat every pair between them.
//
// Even N: W = C + reverse(C), C a Hamiltonian cycle of the
// grid that ends with the reset tail (serpentine over
// columns 1..N-1, rows 0..N-2, then the top row right-to-
// left, then column 0 down).  Every cell is visited once,
// so reverse(C) has exactly the reversed first-visit
// order.  |W| = 2N^2 <= 5000.
//
// Odd N: no Hamiltonian cycle exists.  W = C' + rev(C') +
// P + rev(P), where C' is the even construction on the
// (N-1)x(N-1) subgrid at the origin (handles all pairs
// inside the subgrid) and P is the perimeter cycle of the
// full grid (handles every pair touching the last row or
// column; mixed pairs are covered because the subgrid
// blocks never leave the subgrid and the perimeter never
// enters the interior).  |W| = 2(N-1)^2 + 8(N-1) <= 4992.
#include <bits/stdc++.h>
using namespace std;

static string reversedStr(const string& W) {
    string out;
    for (int i = (int)W.size() - 1; i >= 0; i--) {
        char c = W[i];
        out += (c == 'R' ? 'L' : c == 'L' ? 'R' : c == 'U' ? 'D' : 'U');
    }
    return out;
}

// Hamiltonian cycle of an even-sized n x n grid anchored at
// (0,0), ending with L^(n-1) D^(n-1).  Requires n even, n >= 2.
static string cycleEven(int n) {
    string out = "R";
    for (int r = 0; r < n - 1; r++) {
        if (r > 0) out += 'U';
        out += string(n - 2, (r % 2 == 0) ? 'R' : 'L');
    }
    out += 'U';
    out += string(n - 1, 'L');
    out += string(n - 1, 'D');
    return out;
}

static string perimeter(int n) {
    return string(n - 1, 'R') + string(n - 1, 'U') +
           string(n - 1, 'L') + string(n - 1, 'D');
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string W;
    if (N % 2 == 0) {
        string C = cycleEven(N);
        W = C + reversedStr(C);
    } else {
        string C = cycleEven(N - 1);
        string P = perimeter(N);
        W = C + reversedStr(C) + P + reversedStr(P);
    }
    cout << W << "\n";
    return 0;
}
