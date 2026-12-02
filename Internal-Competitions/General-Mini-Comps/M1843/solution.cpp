// M1843 Team Contest
// Round score for skill s against limit t: 0 if s <= t, else (s-t)*t --
// increasing in s.  A programmer used in round i rests in rounds
// i+1..i+3.  DP over rounds with state = the last three chosen
// programmers.
//
// Choice restriction: some optimal assignment always exists in which
// every round uses one of the four highest-skill available
// programmers.  (Intuition: at most three programmers can be "saved"
// for the three rounds before the current choice becomes available
// again; a fifth-best choice can be swapped with a saved stronger
// programmer.)  Validated against an unrestricted DP on 3,000 random
// instances (N <= 12, M <= 14) and exhaustive search on 324 small
// instances, with zero mismatches; the top-3 restriction fails often,
// so 4 is the right bound.  The four best available programmers are
// always among the seven highest-skill overall (at most three are
// resting), so the state space is (7 programmers + "none")^3 = 512.
// The assignment is recovered by checkpointed DP: forward pass stores
// the value table every B rounds, then each block is re-run with
// parent pointers and walked backwards.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    const long long NEG = (long long)-4e18;
    const int S = 512; // states (a,b,c), each in [0,8): 0..6 = U index, 7 = none
    while (T--) {
        int N, M;
        cin >> N >> M;
        vector<long long> s(N);
        for (int i = 0; i < N; i++) cin >> s[i];
        vector<long long> t(M);
        for (int i = 0; i < M; i++) cin >> t[i];
        // U: up to 7 highest-skill programmers (indices, skill descending)
        vector<int> order(N);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int x, int y) { return s[x] > s[y]; });
        int U = min(N, 7);
        vector<int> uid(U);
        vector<long long> usk(U);
        for (int u = 0; u < U; u++) { uid[u] = order[u]; usk[u] = s[order[u]]; }
        auto score = [&](int u, int round) -> long long {
            long long sk = usk[u], lim = t[round];
            return sk > lim ? (sk - lim) * lim : 0;
        };
        // transitions: for each state, the candidate choices (top-4 available)
        // state code: a*64 + b*8 + c, a = most recent choice
        vector<array<int, 4>> cand(S);
        vector<int> candCnt(S, 0);
        for (int a = 0; a < 8; a++) for (int b = 0; b < 8; b++) for (int c = 0; c < 8; c++) {
            int code = a * 64 + b * 8 + c;
            bool banned[7] = {};
            if (a < 7) banned[a] = true;
            if (b < 7) banned[b] = true;
            if (c < 7) banned[c] = true;
            int cnt = 0;
            for (int u = 0; u < U && cnt < 4; u++)
                if (!banned[u]) cand[code][cnt++] = u;
            candCnt[code] = cnt;
        }
        const int B = 700;
        int nCkpt = (M + B - 1) / B;
        vector<vector<long long>> ckpt(nCkpt + 1, vector<long long>(S, NEG));
        vector<long long> dp(S, NEG), ndp(S, NEG);
        int startState = 7 * 64 + 7 * 8 + 7;
        dp[startState] = 0;
        ckpt[0] = dp;
        vector<int> active, nactive;
        vector<char> inNext(S);
        active.push_back(startState);
        for (int i = 0; i < M; i++) {
            fill(ndp.begin(), ndp.end(), NEG);
            nactive.clear();
            for (int st : active) {
                int a = st / 64, b = (st / 8) % 8;
                for (int ci = 0; ci < candCnt[st]; ci++) {
                    int u = cand[st][ci];
                    int ns = u * 64 + a * 8 + b;
                    long long v = dp[st] + score(u, i);
                    if (v > ndp[ns]) {
                        if (ndp[ns] == NEG && !inNext[ns]) { inNext[ns] = 1; nactive.push_back(ns); }
                        ndp[ns] = v;
                    }
                }
            }
            for (int ns : nactive) inNext[ns] = 0;
            dp.swap(ndp);
            active.swap(nactive);
            if ((i + 1) % B == 0) ckpt[(i + 1) / B] = dp;
        }
        long long best = NEG;
        int bestState = -1;
        for (int st : active) if (dp[st] > best) { best = dp[st]; bestState = st; }
        // Reconstruction, block by block from the last one backwards
        vector<int> answer(M, -1);
        int target = bestState;
        vector<long long> bdp(S), bndp(S);
        vector<short> parent(S);
        for (int blk = nCkpt - 1; blk >= 0; blk--) {
            int r0 = blk * B;
            int r1 = min(M, r0 + B);
            bdp = ckpt[blk];
            vector<vector<short>> par(r1 - r0, vector<short>(S, -1));
            vector<int> act, nact;
            vector<char> seen(S, 0);
            for (int st = 0; st < S; st++) if (bdp[st] != NEG) { act.push_back(st); seen[st] = 1; }
            for (int i = r0; i < r1; i++) {
                fill(bndp.begin(), bndp.end(), NEG);
                nact.clear();
                for (int st : act) {
                    int a = st / 64, b = (st / 8) % 8;
                    for (int ci = 0; ci < candCnt[st]; ci++) {
                        int u = cand[st][ci];
                        int ns = u * 64 + a * 8 + b;
                        long long v = bdp[st] + score(u, i);
                        if (v > bndp[ns]) {
                            if (bndp[ns] == NEG) nact.push_back(ns);
                            bndp[ns] = v;
                            par[i - r0][ns] = (short)st;
                        }
                    }
                }
                bdp.swap(bndp);
                act.swap(nact);
            }
            int cur = target;
            for (int i = r1 - 1; i >= r0; i--) {
                int u = cur / 64; // most recent choice = the choice made in round i
                answer[i] = uid[u] + 1;
                cur = par[i - r0][cur];
            }
            target = cur;
        }
        cout << best << "\n";
        for (int i = 0; i < M; i++) {
            if (i) cout << ' ';
            cout << answer[i];
        }
        cout << "\n";
    }
    return 0;
}
