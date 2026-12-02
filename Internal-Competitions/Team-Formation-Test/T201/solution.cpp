#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    long long T;
    if (!(cin >> N >> M >> T)) return 0;
    struct Con { int L, R; long long S; };
    vector<Con> cons(M);
    for (int i = 0; i < M; i++) cin >> cons[i].L >> cons[i].R >> cons[i].S;
    vector<long long> forced(N + 2, 0); // 0 = unforced (values are >= 1)
    vector<Con> zero;
    // DSU "next unassigned position" for painting forced intervals
    vector<int> nxt(N + 3);
    iota(nxt.begin(), nxt.end(), 0);
    function<int(int)> findp = [&](int x) { return nxt[x] == x ? x : nxt[x] = findp(nxt[x]); };
    for (auto &c : cons) {
        if (c.S == 0) { zero.push_back(c); continue; }
        // conflict check: any already-forced position in [L,R] with a different value
        for (int i = c.L; i <= c.R; i++)
            if (forced[i] != 0 && forced[i] != c.S) { cout << "NO\n"; return 0; }
        int i = findp(c.L);
        while (i <= c.R) {
            forced[i] = c.S;
            nxt[i] = i + 1;
            i = findp(i);
        }
    }
    for (auto &c : zero) if (c.L == c.R) { cout << "NO\n"; return 0; }
    if (T == 1) {
        if (!zero.empty()) { cout << "NO\n"; return 0; }
        cout << "YES\n";
        for (int i = 1; i <= N; i++) { if (i > 1) cout << ' '; cout << 1; }
        cout << "\n"; return 0;
    }
    vector<long long> ans(N + 2, 0);
    if (T == 2) {
        // Exact DP: state at each position = (bit, best last-break adjacency).
        // Forced values map: value v -> bit (v-1). A zero-interval [L,R] needs a
        // break in [L, R-1]; arriving at position i with last break l requires
        // l >= Lmax[i] = max{L : zero-interval [L, i]}.
        vector<int> Lmax(N + 2, 0);
        for (auto &c : zero) Lmax[c.R] = max(Lmax[c.R], c.L);
        const int NEG = -1e9;
        // dp[bit] = best (largest) last-break position; parent tracking per position
        vector<array<int, 2>> parBit(N + 2), parEll(N + 2);
        array<int, 2> dp = {NEG, NEG};
        // position 1: no break yet (ell = 0); bit fixed if forced
        for (int b = 0; b < 2; b++) {
            if (forced[1] != 0 && forced[1] - 1 != b) continue;
            if (0 < Lmax[1]) continue;
            dp[b] = 0; parBit[1][b] = -1; parEll[1][b] = 0;
        }
        for (int i = 1; i < N; i++) {
            array<int, 2> ndp = {NEG, NEG};
            for (int b = 0; b < 2; b++) if (dp[b] != NEG) {
                for (int nb = 0; nb < 2; nb++) {
                    if (forced[i + 1] != 0 && forced[i + 1] - 1 != nb) continue;
                    int ell = (nb != b) ? i : dp[b];
                    if (ell < Lmax[i + 1]) continue;
                    if (ell > ndp[nb]) { ndp[nb] = ell; parBit[i + 1][nb] = b; parEll[i + 1][nb] = dp[b]; }
                }
            }
            dp = ndp;
        }
        int b = -1;
        for (int bb = 0; bb < 2; bb++) if (dp[bb] != NEG) b = bb;
        if (b < 0) { cout << "NO\n"; return 0; }
        for (int i = N; i >= 1; i--) {
            ans[i] = b + 1;
            b = parBit[i][b];
        }
        cout << "YES\n";
        for (int i = 1; i <= N; i++) { if (i > 1) cout << ' '; cout << ans[i]; }
        cout << "\n"; return 0;
    }
    // T >= 3: a zero-interval is satisfiable iff it is not fully forced to one
    // value. Construction: breaks at every adjacency that is not forced-equal.
    for (auto &c : zero) {
        bool allForced = true, same = true;
        for (int i = c.L; i <= c.R; i++) {
            if (forced[i] == 0) { allForced = false; break; }
            if (forced[i] != forced[c.L]) same = false;
        }
        if (allForced && same) { cout << "NO\n"; return 0; }
    }
    // segments = maximal runs without a breakable adjacency; colour them in
    // order, with free segments also avoiding the next segment's forced value
    struct Seg { int l, r; long long fv; };
    vector<Seg> segs;
    for (int i = 1; i <= N; ) {
        int j = i;
        long long fv = forced[i];
        while (j < N) {
            bool breakable = !(forced[j] != 0 && forced[j + 1] != 0 && forced[j] == forced[j + 1]);
            if (breakable) break;
            j++;
            if (forced[j] != 0) fv = forced[j];
        }
        segs.push_back({i, j, fv});
        i = j + 1;
    }
    long long prev = 0;
    for (size_t s = 0; s < segs.size(); s++) {
        long long v = segs[s].fv;
        if (v == 0) {
            long long nextFv = (s + 1 < segs.size()) ? segs[s + 1].fv : 0;
            v = 1;
            while (v == prev || v == nextFv) v++;
        }
        for (int k = segs[s].l; k <= segs[s].r; k++) ans[k] = v;
        prev = v;
    }
    cout << "YES\n";
    for (int k = 1; k <= N; k++) { if (k > 1) cout << ' '; cout << ans[k]; }
    cout << "\n";
    return 0;
}
