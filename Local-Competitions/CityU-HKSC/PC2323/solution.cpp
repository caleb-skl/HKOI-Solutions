#include <bits/stdc++.h>
using namespace std;

// PC2323: for each guess-response pair and each letter c,
// let g = occurrences of c in the guess and o = the
// number of 'o' marks on those positions. The marking
// rule (from the statement's worked example) gives
// o = min(g, s_c) where s_c is c's count in the secret.
// Hence a pair forces s_c = o when o < g, and s_c >= o
// when o = g. Over an interval [L, R] the per-letter
// constraints combine independently: lower bounds take
// the max, exact values must all agree. Feasibility and
// the deduced count (sum of per-letter minima) then
// follow from sum lo <= 6 <= sum hi. Range max/min
// queries are answered with sparse tables.

struct SparseMax {
    int n, LOG;
    vector<vector<int>> t;
    vector<int> lg;
    SparseMax() {}
    SparseMax(const vector<int>& a) { build(a); }
    void build(const vector<int>& a) {
        n = (int)a.size();
        LOG = 1;
        while ((1 << LOG) <= n) LOG++;
        t.assign(LOG, vector<int>(n));
        t[0] = a;
        for (int k = 1; k < LOG; k++)
            for (int i = 0; i + (1 << k) <= n; i++)
                t[k][i] = max(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
    }
    int query(int l, int r) const {  // inclusive
        int k = lg[r - l + 1];
        return max(t[k][l], t[k][r - (1 << k) + 1]);
    }
};
struct SparseMin {
    int n, LOG;
    vector<vector<int>> t;
    vector<int> lg;
    SparseMin() {}
    SparseMin(const vector<int>& a) { build(a); }
    void build(const vector<int>& a) {
        n = (int)a.size();
        LOG = 1;
        while ((1 << LOG) <= n) LOG++;
        t.assign(LOG, vector<int>(n));
        t[0] = a;
        for (int k = 1; k < LOG; k++)
            for (int i = 0; i + (1 << k) <= n; i++)
                t[k][i] = min(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
    }
    int query(int l, int r) const {
        int k = lg[r - l + 1];
        return min(t[k][l], t[k][r - (1 << k) + 1]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    const int NEG = -1e9, POS = 1e9;
    // per letter: lb[i] = lower bound from pair i (or NEG),
    // exMax/exMin over exact values of pair i (or NEG/POS)
    vector<SparseMax> lbT(6), exMaxT(6);
    vector<SparseMin> exMinT(6);
    vector<vector<int>> lb(6, vector<int>(N)), ex(6, vector<int>(N, NEG)), exn(6, vector<int>(N, POS));
    for (int i = 0; i < N; i++) {
        string guess, resp;
        cin >> guess >> resp;
        int g[6] = {}, o[6] = {};
        for (int j = 0; j < 6; j++) {
            g[guess[j] - 'a']++;
            if (resp[j] == 'o') o[guess[j] - 'a']++;
        }
        for (int c = 0; c < 6; c++) {
            if (o[c] < g[c]) { ex[c][i] = o[c]; exn[c][i] = o[c]; lb[c][i] = NEG; }
            else { lb[c][i] = o[c]; }
        }
    }
    for (int c = 0; c < 6; c++) {
        lbT[c].build(lb[c]);
        exMaxT[c].build(ex[c]);
        exMinT[c].build(exn[c]);
    }
    while (Q--) {
        int L, R;
        cin >> L >> R;
        --L; --R;
        long long lo[6], hi[6];
        bool bad = false;
        for (int c = 0; c < 6; c++) {
            int emax = exMaxT[c].query(L, R);
            int l = lbT[c].query(L, R);
            if (emax != NEG) {
                int emin = exMinT[c].query(L, R);
                if (emin != emax) bad = true;
                lo[c] = hi[c] = emax;
                if (l > emax) bad = true;
            } else {
                lo[c] = max(l, 0);
                hi[c] = 6;
            }
        }
        long long sumLo = 0, sumHi = 0;
        for (int c = 0; c < 6; c++) { sumLo += lo[c]; sumHi += hi[c]; }
        if (bad || sumLo > 6 || sumHi < 6) {
            cout << -1 << "\n";
            continue;
        }
        long long deduced = 0;
        for (int c = 0; c < 6; c++) {
            long long mn = max(lo[c], 6 - (sumHi - hi[c]));
            deduced += mn;
        }
        cout << deduced << "\n";
    }
    return 0;
}
