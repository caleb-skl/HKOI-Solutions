#include <bits/stdc++.h>
using namespace std;

// PL25E Express Trains.
// A hop i -> k (i < k) exists iff max(A_i, A_k) is smaller than
// every A strictly between them. For a query (U, V) let w be the
// first position of the minimum of A on [U, V]; no hop crosses
// w, so ans = D2(U, w) + D1(w, V), where
//   D1(w, V) = #{z in (w, V] : nextLess[z] > V},
//   D2(U, w) = #{z in [U, w) : prevLess[z] < U},
// with nextLess[z] / prevLess[z] the nearest index to the
// right / left with a strictly smaller A value. (These count
// the jumps of the "always take the farthest landing that does
// not pass the target" greedy on each side of w.) Both counts
// are offline sweeps with a Fenwick tree; w comes from a sparse
// table for first-argmin RMQ.
struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n = 0): n(n), bit(n + 1, 0) {}
    void add(int idx, int delta) { for (; idx <= n; idx += idx & -idx) bit[idx] += delta; }
    int sumPrefix(int idx) const { int s = 0; for (; idx > 0; idx -= idx & -idx) s += bit[idx]; return s; }
    int rangeSum(int l, int r) const { return r < l ? 0 : sumPrefix(r) - sumPrefix(l - 1); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, Q;
    if (!(cin >> N >> M >> Q)) return 0;
    vector<int> A(N + 2, 0);
    for (int i = 1; i <= N; i++) cin >> A[i];
    vector<int> U(Q), V(Q);
    for (int i = 0; i < Q; i++) cin >> U[i] >> V[i];

    // nextLess / prevLess via monotonic stacks (strictly smaller)
    vector<int> nextLess(N + 2, N + 1), prevLess(N + 2, 0);
    vector<int> st;
    for (int z = N; z >= 1; z--) {
        while (!st.empty() && A[st.back()] >= A[z]) st.pop_back();
        nextLess[z] = st.empty() ? N + 1 : st.back();
        st.push_back(z);
    }
    st.clear();
    for (int z = 1; z <= N; z++) {
        while (!st.empty() && A[st.back()] >= A[z]) st.pop_back();
        prevLess[z] = st.empty() ? 0 : st.back();
        st.push_back(z);
    }
    // sparse table for first-argmin on [l, r]
    int LOG = 1;
    while ((1 << LOG) <= N) LOG++;
    vector<vector<int>> up(LOG, vector<int>(N + 1));
    for (int i = 1; i <= N; i++) up[0][i] = i;
    for (int k = 1; k < LOG; k++)
        for (int i = 1; i + (1 << k) - 1 <= N; i++) {
            int x = up[k - 1][i], y = up[k - 1][i + (1 << (k - 1))];
            up[k][i] = (A[x] < A[y] || (A[x] == A[y] && x < y)) ? x : y;
        }
    vector<int> lg(N + 1);
    lg[1] = 0;
    for (int i = 2; i <= N; i++) lg[i] = lg[i / 2] + 1;
    auto argmin = [&](int l, int r) {
        int k = lg[r - l + 1];
        int x = up[k][l], y = up[k][r - (1 << k) + 1];
        return (A[x] < A[y] || (A[x] == A[y] && x < y)) ? x : y;
    };
    vector<int> W(Q);
    for (int i = 0; i < Q; i++) W[i] = argmin(U[i], V[i]);

    vector<long long> ans(Q, 0);
    // D1 sweep: V ascending; BIT holds z with nextLess[z] <= V
    {
        vector<int> byNL(N + 1);
        iota(byNL.begin(), byNL.end(), 0);
        vector<int> pos(N + 1);
        iota(pos.begin(), pos.end(), 0);
        sort(pos.begin() + 1, pos.end(), [&](int x, int y) { return nextLess[x] < nextLess[y]; });
        vector<int> qord(Q);
        iota(qord.begin(), qord.end(), 0);
        sort(qord.begin(), qord.end(), [&](int x, int y) { return V[x] < V[y]; });
        Fenwick bit(N + 2);
        size_t ptr = 1;
        for (int qi : qord) {
            while (ptr <= (size_t)N && nextLess[pos[ptr]] <= V[qi]) {
                bit.add(pos[ptr], 1);
                ptr++;
            }
            int w = W[qi];
            int cntLE = bit.rangeSum(w + 1, V[qi]);
            ans[qi] += (long long)(V[qi] - w) - cntLE;
        }
    }
    // D2 sweep: U descending; BIT holds z with prevLess[z] < U
    {
        vector<int> pos(N + 1);
        iota(pos.begin(), pos.end(), 0);
        sort(pos.begin() + 1, pos.end(), [&](int x, int y) { return prevLess[x] > prevLess[y]; });
        vector<int> qord(Q);
        iota(qord.begin(), qord.end(), 0);
        sort(qord.begin(), qord.end(), [&](int x, int y) { return U[x] > U[y]; });
        Fenwick bit(N + 2);
        size_t ptr = 1;
        int curU = N + 1;
        // start: add all z with prevLess[z] < N+1, i.e. all of them
        while (ptr <= (size_t)N) { bit.add(pos[ptr], 1); ptr++; }
        // remove as curU decreases: maintain map prevLess -> positions
        vector<vector<int>> byPL(N + 2);
        for (int z = 1; z <= N; z++) byPL[prevLess[z]].push_back(z);
        for (int qi : qord) {
            while (curU > U[qi]) {
                curU--;
                for (int z : byPL[curU]) bit.add(z, -1);
            }
            int w = W[qi];
            ans[qi] += bit.rangeSum(U[qi], w - 1);
        }
    }
    for (int i = 0; i < Q; i++) cout << ans[i] << '\n';
    return 0;
}
