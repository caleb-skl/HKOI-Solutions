// M24BC Conform to the Median
// Operations: set A[L..R] all to their (lower) median; add X to
// A[L..R]; point query. Solved with an Old Driver Tree (Chtholly):
// a map of disjoint constant intervals. Range add splits at the
// boundaries and bumps each interval's stored value; a median
// assignment splits at the boundaries, reads the (value, length)
// pairs inside, finds the weighted lower median, and collapses
// the whole range into one interval. Every interval removed by a
// collapse was created by an earlier split, and each operation
// creates O(1) splits, so the total work is O((N + Q) log N)
// amortised.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<int64> A(N + 2);
    for (int i = 1; i <= N; i++) cin >> A[i];
    // intervals keyed by left end: l -> {r, val}
    map<int, pair<int, int64>> odt;
    for (int i = 1; i <= N; ) {
        int j = i;
        while (j < N && A[j + 1] == A[i]) ++j;
        odt[i] = {j, A[i]};
        i = j + 1;
    }
    auto split = [&](int pos) -> map<int, pair<int, int64>>::iterator {
        if (pos > N) return odt.end();
        auto it = odt.lower_bound(pos);
        if (it != odt.end() && it->first == pos) return it;
        --it;  // interval containing pos
        int l = it->first, r = it->second.first;
        int64 v = it->second.second;
        it->second.first = pos - 1;
        odt[pos] = {r, v};
        return odt.find(pos);
    };
    while (Q--) {
        int type; cin >> type;
        if (type == 1) {
            int L, R; cin >> L >> R;
            auto itR = split(R + 1), itL = split(L);
            vector<pair<int64, int64>> segs;  // (value, length)
            int64 total = 0;
            for (auto it = itL; it != itR; ++it) {
                int64 len = (int64)it->second.first - it->first + 1;
                segs.push_back({it->second.second, len});
                total += len;
            }
            sort(segs.begin(), segs.end());
            int64 need = (total + 1) / 2;     // lower median rank
            int64 med = segs.back().first, acc = 0;
            for (auto &sg : segs) {
                acc += sg.second;
                if (acc >= need) { med = sg.first; break; }
            }
            odt.erase(itL, itR);
            odt[L] = {R, med};
        } else if (type == 2) {
            int64 X; int L, R;
            cin >> X >> L >> R;
            auto itR = split(R + 1), itL = split(L);
            for (auto it = itL; it != itR; ++it) it->second.second += X;
        } else {
            int X; cin >> X;
            auto it = prev(odt.upper_bound(X));
            cout << it->second.second << "\n";
        }
    }
    return 0;
}
