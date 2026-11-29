// M2352 Prisoners' Gamble
//
// D drawers hold a permutation of 1..D. The guard may inspect every
// drawer and broadcasts one binary string; afterwards each prisoner,
// seeing only the broadcast, may open at most Q drawers and must find
// the drawer containing their own number. The calls share no state:
// everything a prisoner knows comes from the broadcast.
//
// Partition the drawers into G = ceil(D / Q) consecutive groups of at
// most Q drawers each. The guard opens every drawer, and for each
// prisoner id (in order 1..D) broadcasts the index of the group that
// contains the drawer holding number id, using exactly
// ceil(log2(G)) bits per prisoner (0 bits when G = 1). Prisoner id
// decodes its group index and opens every drawer of that group - at
// most Q opens - so it is guaranteed to find its number.
//
// Broadcast length is D * ceil(log2(G)): 8 bits for D = 8, Q = 4
// (G = 2, matching the sample's "Accepted: 8 bits") and 200 bits for
// D = 100, Q = 25 (G = 4), which under subtask 2's formula scores
// 139.1 - 21.5 * ln(200) ~= 25.2 of its 90 points.
#include <bits/stdc++.h>
using namespace std;

int Open(int drawer);  // provided by the grader

namespace {

// Number of groups of size at most Q covering D drawers.
int groupCount(int D, int Q) { return (D + Q - 1) / Q; }

// Bits used per prisoner: ceil(log2(G)), and 0 when there is one group.
int bitsPerPrisoner(int D, int Q) {
    int G = groupCount(D, Q);
    int b = 0;
    while ((1 << b) < G) b++;
    return b;
}

}  // namespace

vector<bool> Guard(int D, int Q) {
    int bp = bitsPerPrisoner(D, Q);
    // drawerOf[x] = drawer (1-based) containing number x.
    vector<int> drawerOf(D + 1, 0);
    for (int drawer = 1; drawer <= D; drawer++) drawerOf[Open(drawer)] = drawer;
    vector<bool> b;
    b.reserve((size_t)D * bp);
    for (int id = 1; id <= D; id++) {
        int g = (drawerOf[id] - 1) / Q;  // group index, 0 <= g < G
        for (int k = bp - 1; k >= 0; k--) b.push_back((g >> k) & 1);
    }
    return b;
}

void Prisoner(int D, int Q, int id, vector<bool> b) {
    int bp = bitsPerPrisoner(D, Q);
    int g = 0;
    for (int k = 0; k < bp; k++)
        g = (g << 1) | (b[(size_t)(id - 1) * bp + k] ? 1 : 0);
    int first = g * Q + 1;                 // first drawer of the group
    int last = min(first + Q - 1, D);      // last drawer of the group
    for (int drawer = first; drawer <= last; drawer++)
        if (Open(drawer) == id) return;    // found; at most Q opens used
}
