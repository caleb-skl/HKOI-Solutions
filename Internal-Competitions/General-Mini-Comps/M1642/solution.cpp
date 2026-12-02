// M1642 Scientific Battalion
// Operation p: with v = a[p], the positions i >= p with a[i] <= v keep
// their positions as a set, and their values are sorted ascending into
// them. The total inversion count changes by exactly minus the number of
// inversions inside the participant subsequence before the operation:
// pairs with exactly one endpoint outside the participant set depend only
// on the participant value multiset (a pair with a "wall" (value > v) on
// the right is never an inversion; with a wall on the left it always is),
// and the participant position set does not change.
// Simulation: sqrt decomposition. Each block keeps a sorted copy of its
// values; participants are gathered in position order, their inversions
// counted with a Fenwick tree over compressed values, subtracted from
// the total, and the sorted values are written back.
#include <bits/stdc++.h>
using namespace std;

struct FenwickReset {
    int n;
    vector<int> bit;
    vector<int> touched;
    FenwickReset(int n = 0) { init(n); }
    void init(int n_) { n = n_; bit.assign(n + 2, 0); }
    void add(int idx, int delta) {
        for (int i = idx; i <= n; i += i & -i) {
            if (bit[i] == 0 && delta != 0) touched.push_back(i);
            bit[i] += delta;
        }
    }
    int sumPrefix(int idx) const {
        int s = 0;
        for (int i = idx; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    void reset() {
        for (int i : touched) bit[i] = 0;
        touched.clear();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<int> ps(m);
    for (int i = 0; i < m; i++) { cin >> ps[i]; --ps[i]; }
    // coordinate compression (the multiset of values never changes)
    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int D = (int)vals.size();
    for (int i = 0; i < n; i++) a[i] = int(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
    FenwickReset bit(D + 2);
    long long totalInv = 0;
    for (int i = 0; i < n; i++) {
        totalInv += (long long)i - bit.sumPrefix(a[i]);
        bit.add(a[i], 1);
    }
    bit.reset();
    // sqrt decomposition
    const int B = 1024;
    int nb = (n + B - 1) / B;
    vector<vector<int>> sortedBlk(nb);
    vector<char> blkSorted(nb, 0);
    auto rebuild = [&](int b) {
        int L = b * B, R = min(n, L + B);
        sortedBlk[b].assign(a.begin() + L, a.begin() + R);
        sort(sortedBlk[b].begin(), sortedBlk[b].end());
        blkSorted[b] = 1;
        for (int i = L + 1; i < R; i++) if (a[i] < a[i - 1]) { blkSorted[b] = 0; break; }
    };
    for (int b = 0; b < nb; b++) rebuild(b);
    string out;
    out += to_string(totalInv);
    out += '\n';
    vector<int> partPos;
    vector<int> partVals;
    vector<int> touchedBlocks;
    partPos.reserve(n);
    partVals.reserve(n);
    for (int qi = 0; qi < m; qi++) {
        int p = ps[qi];
        int v = a[p];
        partPos.clear();
        partVals.clear();
        touchedBlocks.clear();
        long long invP = 0;
        long long seen = 0;
        int b0 = p / B;
        for (int b = b0; b < nb; b++) {
            int L = b * B, R = min(n, L + B);
            if (sortedBlk[b].front() > v) continue; // no participants in this block
            touchedBlocks.push_back(b);
            int start = (b == b0) ? p : L;
            if (blkSorted[b] && start == L && sortedBlk[b].back() <= v) {
                // whole block participates, already in ascending order:
                // zero internal inversions; only cross pairs with earlier
                // participants, handled run by run over distinct values.
                for (size_t j = 0; j < sortedBlk[b].size(); ) {
                    size_t j2 = j;
                    while (j2 < sortedBlk[b].size() && sortedBlk[b][j2] == sortedBlk[b][j]) j2++;
                    int u = sortedBlk[b][j];
                    long long f = (long long)(j2 - j);
                    invP += f * (seen - bit.sumPrefix(u));
                    bit.add(u, (int)f);
                    seen += f;
                    j = j2;
                }
                for (int i = L; i < R; i++) partPos.push_back(i);
                partVals.insert(partVals.end(), sortedBlk[b].begin(), sortedBlk[b].end());
            } else {
                for (int i = start; i < R; i++) {
                    if (a[i] <= v) {
                        invP += seen - bit.sumPrefix(a[i]);
                        bit.add(a[i], 1);
                        seen++;
                        partPos.push_back(i);
                        partVals.push_back(a[i]);
                    }
                }
            }
        }
        bit.reset();
        totalInv -= invP;
        sort(partVals.begin(), partVals.end());
        for (size_t j = 0; j < partPos.size(); j++) a[partPos[j]] = partVals[j];
        for (int b : touchedBlocks) rebuild(b);
        out += to_string(totalInv);
        out += '\n';
    }
    cout << out;
    return 0;
}
