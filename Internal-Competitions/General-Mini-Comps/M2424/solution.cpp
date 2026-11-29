#include <bits/stdc++.h>
using namespace std;

// M2424 Binary Strings. T is the alternating string 0101... of
// length M. An occurrence can start at p only if every fixed
// character of S in [p, p+M) already matches T; two occurrences of
// the same parity are always compatible (they force the same values
// on shared positions), while two of opposite parity conflict iff
// their windows overlap. Hence in the sorted order of chosen starts,
// only consecutive chosen starts matter: same parity is always fine,
// opposite parity needs distance >= M. If the previous chosen start
// is q, the new window [p, p+M) only uncovers '?'s in
// [max(p, q+M), p+M), so the extra replacement cost depends only on
// the previous chosen start: a DP over feasible starts with
// lexicographic (max occurrences, min replacements), using segment
// trees over the two parity classes for the transitions.

struct SegTree {
    struct Node { int cnt; long long val; }; // maximise cnt, then minimise val
    int n;
    vector<Node> t;
    SegTree(int n = 0): n(n), t(4 * max(n, 1), {-1, (long long)4e18}) {}
    static Node merge(const Node &a, const Node &b) {
        if (a.cnt != b.cnt) return a.cnt > b.cnt ? a : b;
        return a.val <= b.val ? a : b;
    }
    void update(int v, int tl, int tr, int pos, Node val) {
        if (tl == tr) { t[v] = merge(t[v], val); return; }
        int tm = (tl + tr) / 2;
        if (pos <= tm) update(2 * v, tl, tm, pos, val);
        else update(2 * v + 1, tm + 1, tr, pos, val);
        t[v] = merge(t[2 * v], t[2 * v + 1]);
    }
    void update(int pos, Node val) { if (n) update(1, 0, n - 1, pos, val); }
    Node query(int v, int tl, int tr, int l, int r) {
        if (l > r) return {-1, (long long)4e18};
        if (l == tl && r == tr) return t[v];
        int tm = (tl + tr) / 2;
        return merge(query(2 * v, tl, tm, l, min(r, tm)), query(2 * v + 1, tm + 1, tr, max(l, tm + 1), r));
    }
    Node query(int l, int r) {
        if (l > r || n == 0) return {-1, (long long)4e18};
        return query(1, 0, n - 1, l, r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    string S; cin >> S;
    if (M > N) { cout << 0 << "\n0\n"; return 0; }
    // '?' prefix counts
    vector<int> qpre(N + 1, 0);
    for (int i = 0; i < N; i++) qpre[i + 1] = qpre[i] + (S[i] == '?');
    auto qmarks = [&](int l, int r) { return qpre[r] - qpre[l]; }; // [l, r)
    // feasibility of each start p: no fixed char in [p, p+M) conflicts with T
    int P = N - M + 1;
    vector<int> bad(N + 1, 0); // difference array over starts by parity handling below
    vector<vector<int>> forb(2); // per parity of p: difference arrays
    vector<int> diff0(P + 1, 0), diff1(P + 1, 0);
    for (int x = 0; x < N; x++) {
        if (S[x] == '?') continue;
        int v = S[x] - '0';
        // starts p in [x-M+1, x] with p % 2 != (x - v) % 2 are forbidden
        int needPar = ((x - v) % 2 + 2) % 2;
        int lo = max(0, x - M + 1), hi = min(x, P - 1);
        if (lo > hi) continue;
        // forbid parity 1-needPar in [lo, hi]
        vector<int> &df = (needPar == 0) ? diff1 : diff0;
        df[lo]++; df[hi + 1]--;
    }
    vector<int> feas;
    vector<int> idxInParity(P, -1);
    vector<vector<int>> parPos(2);
    int run0 = 0, run1 = 0;
    for (int p = 0; p < P; p++) {
        run0 += diff0[p]; run1 += diff1[p];
        int forbids = (p % 2 == 0) ? run0 : run1;
        if (forbids == 0) {
            idxInParity[p] = (int)parPos[p % 2].size();
            parPos[p % 2].push_back(p);
            feas.push_back(p);
        }
    }
    if (feas.empty()) { cout << 0 << "\n0\n"; return 0; }
    SegTree segAll((int)feas.size()), segPar[2] = {SegTree((int)parPos[0].size()), SegTree((int)parPos[1].size())};
    unordered_map<int, int> feasIdx;
    for (int i = 0; i < (int)feas.size(); i++) feasIdx[feas[i]] = i;
    int bestCnt = 0;
    long long bestCost = 0;
    // dp over feasible starts in increasing order; store per start its (cnt, cost)
    for (int p : feas) {
        int full = qmarks(p, p + M);
        // candidate 1: start fresh
        int cnt = 1;
        long long cost = full;
        // candidate 2: previous chosen start q <= p - M (any parity): extra cost = full
        {
            int lim = p - M;
            auto it = upper_bound(feas.begin(), feas.end(), lim);
            if (it != feas.begin()) {
                int j = int(it - feas.begin()) - 1;
                auto nd = segAll.query(0, j);
                if (nd.cnt >= 0 && (nd.cnt + 1 > cnt || (nd.cnt + 1 == cnt && nd.val + full < cost))) {
                    cnt = nd.cnt + 1; cost = nd.val + full;
                }
            }
        }
        // candidate 3: previous chosen start q in (p-M, p), same parity:
        // extra cost = qmarks(q + M, p + M) = qpre[p+M] - qpre[q+M];
        // minimise dp[q].cost - qpre[q+M] among max dp[q].cnt
        {
            int par = p % 2;
            const vector<int> &vec = parPos[par];
            int li = upper_bound(vec.begin(), vec.end(), p - M) - vec.begin();
            int ri = idxInParity[p] - 1;
            if (li <= ri) {
                auto nd = segPar[par].query(li, ri);
                if (nd.cnt >= 0 && (nd.cnt + 1 > cnt || (nd.cnt + 1 == cnt && nd.val + qpre[p + M] < cost))) {
                    cnt = nd.cnt + 1; cost = nd.val + qpre[p + M];
                }
            }
        }
        segAll.update(feasIdx[p], {cnt, cost});
        segPar[p % 2].update(idxInParity[p], {cnt, cost - qpre[p + M]});
        if (cnt > bestCnt || (cnt == bestCnt && cost < bestCost)) { bestCnt = cnt; bestCost = cost; }
    }
    cout << bestCnt << "\n" << bestCost << "\n";
    return 0;
}
