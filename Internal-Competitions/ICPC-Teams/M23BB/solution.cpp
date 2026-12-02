// M23BB Bocchi the Mod!
// Maximise (subarray sum mod K); among maxima take the longest
// subarray. With prefix sums P_t = (A_1 + ... + A_t) mod K, a
// subarray (l+1..r) has value (P_r - P_l) mod K. For fixed r, if
// any earlier prefix value exceeds P_r, the best partner is the
// smallest such value (the wrap-around value K - (P_l - P_r)
// always beats any non-wrapping value, since their difference is
// K - (P_l - P_min) > 0); otherwise the best partner is the
// global minimum prefix value. For the chosen value, the earliest
// occurrence gives the longest length. A Fenwick tree over the
// compressed prefix values maintains which values are present
// (with earliest indices) and finds successors by order
// statistics, all in O(log N) per position.
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n = 0) : n(n), bit(n + 1, 0) {}
    void add(int idx, int delta) {  // 0-indexed
        for (int i = idx + 1; i <= n; i += i & -i) bit[i] += delta;
    }
    int sumPrefix(int idx) const {  // sum over [0..idx]
        int s = 0;
        for (int i = idx + 1; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    // Smallest idx with sumPrefix(idx) >= k (k >= 1, must exist).
    int kth(int k) const {
        int idx = 0;
        int pw = 1;
        while ((pw << 1) <= n) pw <<= 1;
        for (int step = pw; step; step >>= 1) {
            int nxt = idx + step;
            if (nxt <= n && bit[nxt] < k) { k -= bit[nxt]; idx = nxt; }
        }
        return idx;  // 0-indexed position = idx (since idx is count of elements before)
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> A(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];
    vector<long long> P(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        P[i] = (P[i - 1] + A[i]) % K;
    }
    vector<long long> vals = P;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int U = (int)vals.size();
    auto comp = [&](long long v) {
        return (int)(lower_bound(vals.begin(), vals.end(), v) - vals.begin());
    };
    Fenwick ft(U);
    vector<int> earliest(U, INT_MAX);
    vector<char> present(U, 0);
    int total = 0;
    auto insert = [&](long long v, int idx) {
        int c = comp(v);
        if (!present[c]) {
            present[c] = 1;
            earliest[c] = idx;
            ft.add(c, 1);
            total++;
        }
    };
    insert(P[0], 0);
    long long bestVal = -1;
    int bestLen = 0;
    for (int r = 1; r <= N; r++) {
        int c = comp(P[r]);
        int le = ft.sumPrefix(c);          // present values <= P[r]
        long long residue;
        int l;
        if (total - le > 0) {               // a larger prefix value exists
            int s = ft.kth(le + 1);
            residue = P[r] - vals[s] + K;
            l = earliest[s];
        } else {                            // use the global minimum
            int s = ft.kth(1);
            residue = P[r] - vals[s];
            l = earliest[s];
        }
        int len = r - l;
        if (residue > bestVal || (residue == bestVal && len > bestLen)) {
            bestVal = residue;
            bestLen = len;
        }
        insert(P[r], r);
    }
    cout << bestVal << ' ' << bestLen << "\n";
    return 0;
}
