// M1753 Number of Inversions
// Online point updates: update i sets position
// ((a_i * ans_{i-1} + b_i - 1) % N) + 1 to c_i; print ans_0..ans_Q.
// The inversion delta of changing a[pos] from old to nw is
//   #{j < pos: a[j] > nw} + #{j > pos: a[j] < nw}
// - #{j < pos: a[j] > old} - #{j > pos: a[j] < old},
// answered with a sqrt decomposition over positions (sorted
// blocks give range value-count queries in O(sqrt N)).  Initial
// inversions by coordinate compression + Fenwick (all c_i are
// known from the input, so compression is possible offline).
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n = 0): n(n), bit(n + 1, 0) {}
    void add(int idx, int delta) { for (; idx <= n; idx += idx & -idx) bit[idx] += delta; }
    long long sumPrefix(int idx) const {
        long long s = 0;
        for (; idx > 0; idx -= idx & -idx) s += bit[idx];
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<long long> e(N);
    for (int i = 0; i < N; i++) cin >> e[i];
    vector<long long> A(Q), B(Q), C(Q);
    vector<long long> allVals(e.begin(), e.end());
    for (int i = 0; i < Q; i++) {
        cin >> A[i] >> B[i] >> C[i];
        allVals.push_back(C[i]);
    }
    // compression
    vector<long long> sortedVals = allVals;
    sort(sortedVals.begin(), sortedVals.end());
    sortedVals.erase(unique(sortedVals.begin(), sortedVals.end()), sortedVals.end());
    auto comp = [&](long long v) {
        return (int)(lower_bound(sortedVals.begin(), sortedVals.end(), v) - sortedVals.begin()) + 1; // 1-based
    };
    vector<int> a(N);
    for (int i = 0; i < N; i++) a[i] = comp(e[i]);
    // initial inversions
    long long ans = 0;
    {
        Fenwick ft((int)sortedVals.size() + 2);
        for (int i = N - 1; i >= 0; i--) {
            ans += ft.sumPrefix(a[i] - 1);
            ft.add(a[i], 1);
        }
    }
    // sqrt decomposition over positions with sorted blocks
    int BS = 350;
    int nb = (N + BS - 1) / BS;
    vector<vector<int>> blocks(nb);
    for (int i = 0; i < N; i++) blocks[i / BS].push_back(a[i]);
    for (auto& bl : blocks) sort(bl.begin(), bl.end());
    auto rangeCountLess = [&](int l, int r, int val) -> long long {
        // count of a[l..r] (inclusive) with value < val; empty if l > r
        if (l > r) return 0;
        long long cnt = 0;
        int bl = l / BS, br = r / BS;
        if (bl == br) {
            for (int i = l; i <= r; i++) if (a[i] < val) cnt++;
            return cnt;
        }
        int endL = (bl + 1) * BS - 1;
        for (int i = l; i <= endL; i++) if (a[i] < val) cnt++;
        for (int b = bl + 1; b <= br - 1; b++) {
            cnt += lower_bound(blocks[b].begin(), blocks[b].end(), val) - blocks[b].begin();
        }
        int startR = br * BS;
        for (int i = startR; i <= r; i++) if (a[i] < val) cnt++;
        return cnt;
    };
    auto rangeCountGreater = [&](int l, int r, int val) -> long long {
        if (l > r) return 0;
        long long total = (r - l + 1);
        // count <= val
        long long cntLE = 0;
        int bl = l / BS, br = r / BS;
        if (bl == br) {
            for (int i = l; i <= r; i++) if (a[i] <= val) cntLE++;
            return total - cntLE;
        }
        int endL = (bl + 1) * BS - 1;
        for (int i = l; i <= endL; i++) if (a[i] <= val) cntLE++;
        for (int b = bl + 1; b <= br - 1; b++) {
            cntLE += upper_bound(blocks[b].begin(), blocks[b].end(), val) - blocks[b].begin();
        }
        int startR = br * BS;
        for (int i = startR; i <= r; i++) if (a[i] <= val) cntLE++;
        return total - cntLE;
    };
    string out;
    out.reserve((Q + 1) * 8);
    out += to_string(ans);
    out += '\n';
    vector<int> ccomp(Q);
    for (int i = 0; i < Q; i++) ccomp[i] = comp(C[i]);
    for (int i = 0; i < Q; i++) {
        long long pos0 = ( (__int128)A[i] * ans + B[i] - 1) % N; // 0-based position
        int pos = (int)pos0;
        int old = a[pos];
        int nw = ccomp[i];
        if (nw != old) {
            long long delta = 0;
            delta += rangeCountGreater(0, pos - 1, nw);
            delta += rangeCountLess(pos + 1, N - 1, nw);
            delta -= rangeCountGreater(0, pos - 1, old);
            delta -= rangeCountLess(pos + 1, N - 1, old);
            ans += delta;
            // update structures
            auto& bl = blocks[pos / BS];
            auto it = lower_bound(bl.begin(), bl.end(), old);
            bl.erase(it);
            bl.insert(lower_bound(bl.begin(), bl.end(), nw), nw);
            a[pos] = nw;
        }
        out += to_string(ans);
        out += '\n';
    }
    cout << out;
    return 0;
}
