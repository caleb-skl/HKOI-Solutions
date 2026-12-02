// M1602 Valentine Roses
// Minimum swaps (any two cells) to reach the concentric
// target.  Classify misplaced cells by (current colour,
// needed colour): direct pairs (a,b)/(b,a) are fixed by
// one swap each; the rest form 3-cycles, each needing two
// swaps.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int target[5][5];
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++) {
            int ring = min(min(i, 4 - i), min(j, 4 - j));
            target[i][j] = ring + 1; // ring 0 -> 1, ring 1 -> 2, centre -> 3
        }
    int c[4][4] = {};
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++) {
            int v;
            if (!(cin >> v)) return 0;
            if (v != target[i][j]) c[v][target[i][j]]++;
        }
    int swaps = 0, rest = 0;
    for (int a = 1; a <= 3; a++)
        for (int b = a + 1; b <= 3; b++) {
            int d = min(c[a][b], c[b][a]);
            swaps += d;
            rest += (c[a][b] - d) + (c[b][a] - d);
        }
    swaps += 2 * (rest / 3);
    cout << swaps << "\n";
    return 0;
}
