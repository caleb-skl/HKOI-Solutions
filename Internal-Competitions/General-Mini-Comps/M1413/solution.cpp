// M1413 Energy Level
// The minimum number of energy levels is the chromatic number of the
// d-bond graph (at most 26 vertices; the answer is guaranteed < 10).
// Solved exactly with a DSATUR branch-and-bound: always branch on the
// uncoloured vertex with the most distinct neighbouring colours, try
// its feasible colours in order, and prune against the incumbent.
// A greedy colouring provides the initial upper bound.
#include <bits/stdc++.h>
using namespace std;

int n;
uint32_t adjMask[26];
int colorOf[26];
int bestAns;

int greedyUpperBound() {
    int c[26];
    fill(begin(c), end(c), -1);
    int used = 0;
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [](int x, int y) {
        return __builtin_popcount(adjMask[x]) > __builtin_popcount(adjMask[y]);
    });
    for (int v : order) {
        uint32_t forbidden = 0;
        uint32_t nb = adjMask[v];
        while (nb) {
            int u = __builtin_ctz(nb);
            nb &= nb - 1;
            if (c[u] >= 0) forbidden |= (1u << c[u]);
        }
        int col = 0;
        while (forbidden & (1u << col)) col++;
        c[v] = col;
        used = max(used, col + 1);
    }
    return used;
}

void dsatur(int coloured, int used) {
    if (used >= bestAns) return;
    if (coloured == n) {
        bestAns = used;
        return;
    }
    // pick uncoloured vertex with max saturation (ties: max degree)
    int sel = -1, selSat = -1, selDeg = -1;
    uint32_t selForbid = 0;
    for (int v = 0; v < n; v++) {
        if (colorOf[v] >= 0) continue;
        uint32_t forbid = 0;
        uint32_t nb = adjMask[v];
        while (nb) {
            int u = __builtin_ctz(nb);
            nb &= nb - 1;
            if (colorOf[u] >= 0) forbid |= (1u << colorOf[u]);
        }
        int sat = __builtin_popcount(forbid);
        int deg = __builtin_popcount(adjMask[v]);
        if (sat > selSat || (sat == selSat && deg > selDeg)) {
            sel = v; selSat = sat; selDeg = deg; selForbid = forbid;
        }
    }
    for (int col = 0; col < used; col++) {
        if (selForbid & (1u << col)) continue;
        colorOf[sel] = col;
        dsatur(coloured + 1, used);
        colorOf[sel] = -1;
    }
    if (used + 1 < bestAns) {
        colorOf[sel] = used;
        dsatur(coloured + 1, used + 1);
        colorOf[sel] = -1;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    bool first = true;
    while (cin >> N) {
        if (N == 0) break;
        n = N;
        for (int i = 0; i < n; i++) adjMask[i] = 0;
        string line;
        for (int i = 0; i < n; i++) {
            cin >> line;
            // format X:NEIGHBOURS
            size_t colon = line.find(':');
            for (size_t t = colon + 1; t < line.size(); t++) {
                int u = line[t] - 'A';
                if (u >= 0 && u < n) {
                    adjMask[i] |= (1u << u);
                    adjMask[u] |= (1u << i);
                }
            }
        }
        fill(begin(colorOf), end(colorOf), -1);
        bestAns = greedyUpperBound();
        if (bestAns > 1) dsatur(0, 0);
        cout << bestAns << "\n";
        first = false;
    }
    return 0;
}
