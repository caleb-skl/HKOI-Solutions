// PL23D - Decisive Duels
// Inserting '0's never helps David, so only inserted '1's matter.
// Consider the moment David wins, and let t be the number of original
// characters scanned before that moment, with d_t ones and balance
// bal_t = ones - zeros among them. If the winning point is an
// original '1' just after t, the inserted ones needed are
// max(0, k - 1 - d_t, 1 - bal_t); if it is an inserted '1', exactly
// one more. Hence with m1 = that cost minimised over all prefixes of
// the substring and m2 = the same minimised over prefixes just
// before an original '1', the answer is min(m2, m1 + 1).
// In global prefix terms (pref1 = prefix ones, bal[p] = 2*pref1[p]-p)
// the cost at prefix p is max(0, C1 - pref1[p], C2 - bal[p]) with
// C1 = k - 1 + pref1[l-1] and C2 = 1 + bal[l-1]. Feasibility of a
// value v is monotone: pref1[p] >= C1 - v forces p >= p* (binary
// search, pref1 is monotone), and then a range maximum of bal over
// [max(l-1, p*), r] must reach C2 - v. Sparse tables give O(1) range
// maxima; a second table restricted to positions just before a '1'
// serves m2. The answer never exceeds max(k, 2): inserting that many
// '1's at the very start always wins.
#include <bits/stdc++.h>
using namespace std;
const int NEG = -1e9;

struct SparseMax {
    int n, LOG;
    vector<vector<int>> t;
    vector<int> lg;
    SparseMax() {}
    SparseMax(const vector<int> &a) { build(a); }
    void build(const vector<int> &a) {
        n = (int)a.size();
        LOG = 1;
        while ((1 << LOG) <= n) ++LOG;
        t.assign(LOG, {});
        t[0] = a;
        for (int j = 1; j < LOG; j++) {
            t[j].assign(n, NEG);
            for (int i = 0; i + (1 << j) <= n; i++)
                t[j][i] = max(t[j - 1][i], t[j - 1][i + (1 << (j - 1))]);
        }
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
    }
    int rangeMax(int l, int r) const { // inclusive
        if (l > r) return NEG;
        int j = lg[r - l + 1];
        return max(t[j][l], t[j][r - (1 << j) + 1]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    string S;
    cin >> S;
    vector<int> pref1(N + 1, 0);
    for (int i = 0; i < N; i++) pref1[i + 1] = pref1[i] + (S[i] == '1');
    vector<int> bal(N + 1), balB(N + 1, NEG);
    for (int p = 0; p <= N; p++) {
        bal[p] = 2 * pref1[p] - p;
        if (p < N && S[p] == '1') balB[p] = bal[p];
    }
    SparseMax stBal(bal), stBalB(balB);

    string out;
    for (int i = 0; i < Q; i++) {
        int l, r;
        long long k;
        cin >> l >> r >> k;
        int L = l - 1; // prefix index of substring start
        long long C1 = k - 1 + pref1[L];
        long long C2 = 1 + bal[L];
        int hi = (int)max<long long>(k, 2);
        auto feasible = [&](const SparseMax &st, int rLim, int v) -> bool {
            long long need1 = C1 - v;
            int pstar = lower_bound(pref1.begin(), pref1.end(), (int)min<long long>(need1, INT_MAX)) - pref1.begin();
            if (need1 <= 0) pstar = 0;
            int lo = max(L, pstar);
            if (lo > rLim) return false;
            return st.rangeMax(lo, rLim) >= C2 - v;
        };
        auto minFeasible = [&](const SparseMax &st, int rLim) -> int {
            if (!feasible(st, rLim, hi)) return INT_MAX;
            int lo = -1, h = hi;
            while (h - lo > 1) {
                int mid = lo + (h - lo) / 2;
                if (feasible(st, rLim, mid)) h = mid; else lo = mid;
            }
            return h;
        };
        int m1 = minFeasible(stBal, r);
        int m2 = minFeasible(stBalB, r - 1);
        int ans = min(m2, m1 + 1);
        out += to_string(ans);
        out += '\n';
    }
    cout << out;
    return 0;
}
