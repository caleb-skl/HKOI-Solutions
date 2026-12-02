#include <bits/stdc++.h>
using namespace std;

// M1941 Flawed Four. Each switch is a binary string of length
// L <= 64, i.e. a vector over GF(2), stored as a uint64 mask.
// Toggling a set of switches leaves every bulb unchanged iff
// the XOR of their masks is 0. Find a non-empty set of at most
// 4 indices with XOR 0, or report -1.
//
// The four sizes are searched in increasing order:
//   size 1: a zero mask;
//   size 2: two equal masks (hash map);
//   size 3: t_i ^ t_j = t_k for some k distinct from i, j —
//           for every pair, look the XOR up in the mask map;
//   size 4: t_i ^ t_j = t_k ^ t_l with {i,j} disjoint from
//           {k,l} — enumerate all pair XORs (~3.1M at N=2500),
//           sort them, and find two pairs with the same XOR and
//           disjoint index sets.
// This is complete: any dependency of size <= 4 is caught by
// its own case. (In the size-4 scan, two different pairs with
// the same XOR are in fact automatically disjoint once all
// masks are distinct — pairs sharing an index would force two
// masks to be equal — but the disjointness is checked
// explicitly anyway.)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, L;
    if (!(cin >> N >> L)) return 0;
    vector<unsigned long long> t(N);
    string s;
    for (int i = 0; i < N; ++i) {
        cin >> s;
        unsigned long long m = 0;
        int lim = min(L, (int)s.size());
        for (int j = 0; j < lim; ++j)
            if (s[j] == '1') m |= 1ULL << j;
        t[i] = m;
    }

    // Size 1: a zero mask.
    for (int i = 0; i < N; ++i)
        if (t[i] == 0) {
            cout << 1 << "\n" << i + 1 << "\n";
            return 0;
        }

    // Mask -> first index with that mask.
    unordered_map<unsigned long long, int> pos;
    pos.reserve(2 * N + 10);
    for (int i = 0; i < N; ++i) {
        auto it = pos.find(t[i]);
        if (it != pos.end()) {  // Size 2: duplicate masks.
            cout << 2 << "\n" << it->second + 1 << ' ' << i + 1 << "\n";
            return 0;
        }
        pos[t[i]] = i;
    }

    // Size 3: t_i ^ t_j = t_k.
    for (int i = 0; i < N; ++i)
        for (int j = i + 1; j < N; ++j) {
            auto it = pos.find(t[i] ^ t[j]);
            if (it != pos.end() && it->second != i && it->second != j) {
                cout << 3 << "\n"
                     << i + 1 << ' ' << j + 1 << ' ' << it->second + 1 << "\n";
                return 0;
            }
        }

    // Size 4: equal pair XORs from disjoint pairs.
    if (N >= 4) {
        struct Node {
            unsigned long long x;
            int i, j;
        };
        vector<Node> v;
        v.reserve((size_t)N * (N - 1) / 2);
        for (int i = 0; i < N; ++i)
            for (int j = i + 1; j < N; ++j)
                v.push_back({t[i] ^ t[j], i, j});
        sort(v.begin(), v.end(),
             [](const Node &a, const Node &b) { return a.x < b.x; });
        auto disjoint = [](const Node &a, const Node &b) {
            return a.i != b.i && a.i != b.j && a.j != b.i && a.j != b.j;
        };
        for (size_t a = 0; a < v.size();) {
            size_t b = a;
            while (b < v.size() && v[b].x == v[a].x) ++b;
            // Compare each pair in the run against the first few
            // pairs of the run; that suffices (see header note),
            // and the first hit is normally the second pair.
            Node reps[4];
            int rn = 0;
            for (size_t p = a; p < b; ++p) {
                for (int r = 0; r < rn; ++r)
                    if (disjoint(v[p], reps[r])) {
                        cout << 4 << "\n"
                             << reps[r].i + 1 << ' ' << reps[r].j + 1 << ' '
                             << v[p].i + 1 << ' ' << v[p].j + 1 << "\n";
                        return 0;
                    }
                if (rn < 4) reps[rn++] = v[p];
            }
            a = b;
        }
    }

    cout << -1 << "\n";
    return 0;
}
