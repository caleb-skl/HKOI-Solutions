// M25DG Explosive Number
// One explosion replaces each digit d by d copies of d (0 vanishes).
// The map is deterministic, and a string S has a preimage iff every
// maximal run of digit d in S has length divisible by d (d >= 1);
// the preimage is then unique: each run of length l becomes l/d
// copies of d. (Preimages with extra 0s exist but are dead ends --
// an image never contains 0 -- so they never lengthen a chain.)
// Hence the explosion count is found by iterating the unique
// reverse step until it fails. A string of all 1s is a fixed point,
// giving arbitrarily long chains (INF); it is the only infinite
// case, since any orbit that loops must lie on a cycle, and the
// explosion map's only cycles are the all-1s fixed points (any
// digit >= 2 makes the length grow once zeros are gone, and zeros
// vanish in one step). Every reverse step at least halves the
// total length of the non-1 runs, so at most ~20 steps occur.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        string S;
        cin >> S;
        bool allOne = true;
        for (char c : S) if (c != '1') { allOne = false; break; }
        if (allOne) { cout << "INF\n"; continue; }
        long long steps = 0;
        string cur = S;
        while (true) {
            string nxt;
            nxt.reserve(cur.size());
            bool ok = true;
            for (size_t i = 0; i < cur.size(); ) {
                size_t j = i;
                while (j < cur.size() && cur[j] == cur[i]) ++j;
                long long len = (long long)(j - i);
                int d = cur[i] - '0';
                if (d == 0 || len % d != 0) { ok = false; break; }
                nxt.append((size_t)(len / d), cur[i]);
                i = j;
            }
            if (!ok) break;
            ++steps;
            cur.swap(nxt);
        }
        cout << steps << "\n";
    }
    return 0;
}
