// M0531 Josephus II Redux
// Inverse of M0512: given the killer sequence k_1..k_{N-1},
// rebuild the tree.  Play the game backwards.  The last
// killer k_{N-1} is the survivor.  Maintain the tree A_i of
// men still alive after round i (initially just the
// survivor) and re-insert the victim v_i of round i with an
// edge to k_i.  Two rules determine v_i:
//  - Forced: k_{i-1} must be alive in A_{i-1}; if it is not in
//    A_i yet, then v_i = k_{i-1} (his death round must be
//    after his last kill, and this is the last chance).
//  - Otherwise v_i was the smallest leaf of A_{i-1}, so it
//    must be smaller than every other leaf of A_{i-1}; take
//    the LARGEST still-unused label below that bound (saving
//    small labels for earlier rounds, whose victims must be
//    smallest leaves too).
// The bound is the smallest leaf of A_i other than k_i (for
// |A_i| = 1 it is the single man).  A victim always enters as
// a leaf.  O(N log N) with ordered sets, N <= 40000.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> k(N + 1, 0); // 1-indexed rounds 1..N-1
    for (int i = 1; i <= N - 1; i++) cin >> k[i];
    int survivor = k[N - 1];
    vector<int> deg(N + 1, 0);
    set<int> aliveLeaves; // leaves of the current tree A_i
    set<int> unused;
    for (int v = 1; v <= N; v++) if (v != survivor) unused.insert(v);
    vector<char> inA(N + 1, 0);
    inA[survivor] = 1;
    int aliveCount = 1;
    vector<pair<int, int>> edges;
    for (int i = N - 1; i >= 1; i--) {
        int ki = k[i];
        int v;
        if (i > 1 && !inA[k[i - 1]]) {
            v = k[i - 1]; // forced
        } else {
            int bound;
            if (aliveCount == 1) {
                bound = ki; // the two finalists: victim < survivor
            } else {
                // smallest leaf of A_i other than ki
                auto it = aliveLeaves.begin();
                if (*it == ki) ++it;
                bound = *it;
            }
            auto it = unused.lower_bound(bound); // first >= bound
            --it; // largest unused label < bound
            v = *it;
        }
        unused.erase(v);
        edges.push_back({v, ki});
        // insert v as a leaf attached to ki
        inA[v] = 1;
        aliveCount++;
        if (deg[ki] == 1) aliveLeaves.erase(ki); // ki stops being a leaf
        deg[ki]++;
        deg[v] = 1;
        aliveLeaves.insert(v);
        if (aliveCount == 2) aliveLeaves.insert(ki); // ki now has degree 1
    }
    for (auto& e : edges) cout << e.first << ' ' << e.second << "\n";
    return 0;
}
