// M0923 Online Maximum Contiguous Subsequence Sum
// Maintain the maximum contiguous subsequence sum (non-empty
// subarrays only) of the whole array under point updates: a
// segment tree whose nodes keep (total sum, best prefix sum,
// best suffix sum, best subarray sum).  Print the MCSS before
// any update and after each of the Q updates (Q + 1 lines).
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

struct Node { int64 sum, pref, suff, best; };
Node mergeNode(const Node& L, const Node& R) {
    Node n;
    n.sum = L.sum + R.sum;
    n.pref = max(L.pref, L.sum + R.pref);
    n.suff = max(R.suff, R.sum + L.suff);
    n.best = max({L.best, R.best, L.suff + R.pref});
    return n;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    int SZ = 1;
    while (SZ < N) SZ <<= 1;
    vector<Node> t(2 * SZ);
    for (int i = 0; i < SZ; i++) {
        int64 v = (i < N ? 0 : 0);
        if (i < N) { cin >> v; }
        t[SZ + i] = {v, v, v, v};
        if (i >= N) t[SZ + i] = {0, (int64)-4e18, (int64)-4e18, (int64)-4e18};
    }
    for (int i = SZ - 1; i >= 1; i--) t[i] = mergeNode(t[2 * i], t[2 * i + 1]);
    string out;
    out += to_string(t[1].best);
    out += '\n';
    for (int i = 0; i < Q; i++) {
        int x; int64 k;
        cin >> x >> k;
        int p = SZ + x - 1;
        t[p] = {k, k, k, k};
        for (p /= 2; p >= 1; p /= 2) {
            t[p] = mergeNode(t[2 * p], t[2 * p + 1]);
            if (p == 1) break;
        }
        out += to_string(t[1].best);
        out += '\n';
    }
    cout << out;
    return 0;
}
