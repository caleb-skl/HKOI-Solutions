#include <bits/stdc++.h>
using namespace std;
const long long LIM = 1000000000LL;
int N;
vector<long long> S, C; // 1-indexed, S ascending, S[0] = 0 sentinel
vector<long long> committed;
long long nodes = 0;
const long long NODE_CAP = 20000000;
struct Chain { int prev = 0, last = 0; }; // indices into S; last=0 -> not started
Chain ch[2];
int answerChoice[105]; // per size: bitmask of chains taking it (for potential debugging)
bool solved = false;
long long freeCnt[2];
Chain finalCh[2];

bool leafCheck() {
    if (ch[0].last == 0 || ch[1].last == 0) return false;
    // per-size slack check
    for (int s = 1; s <= N; s++) {
        long long slack = C[s] - committed[s];
        if (slack < 0) return false;
        int ends = (ch[0].last == s) + (ch[1].last == s);
        if (ends == 0 && slack != 0) return false;
        if (ends == 1 && slack < 1) return false;
        if (ends == 2 && slack < 2) return false;
    }
    // dimension feasibility for ending chains
    long long f[2] = {0, 0};
    for (int r = 0; r < 2; r++) {
        int s = ch[r].last;
        long long slack = C[s] - committed[s];
        int ends = (ch[0].last == s) + (ch[1].last == s);
        if (ends == 1) {
            f[r] = slack;
            if (f[r] * S[s] + S[ch[r].prev] > LIM) return false;
        }
    }
    int s0 = ch[0].last, s1 = ch[1].last;
    if (s0 == s1) {
        long long slack = C[s0] - committed[s0];
        long long cap0 = (LIM - S[ch[0].prev]) / S[s0];
        long long cap1 = (LIM - S[ch[1].prev]) / S[s1];
        long long f0 = max(1LL, slack - cap1);
        if (f0 > min(cap0, slack - 1)) return false;
        f[0] = f0; f[1] = slack - f0;
    }
    freeCnt[0] = f[0]; freeCnt[1] = f[1];
    finalCh[0] = ch[0]; finalCh[1] = ch[1];
    return true;
}

bool canTake(int r, int i, long long &q) {
    if (ch[r].last == 0) { q = 0; return true; } // starts a new chain
    long long num = S[i] - S[ch[r].prev];
    long long den = S[ch[r].last];
    if (num < den || num % den != 0) return false;
    q = num / den;
    return true;
}

void dfs(int i) {
    if (solved) return;
    if (++nodes > NODE_CAP) return;
    if (i > N) { if (leafCheck()) solved = true; return; }
    // subsets of chains taking size i: {0,1}, {0}, {1}; chain 0 must take size 1
    const int masks[3] = {3, 1, 2};
    for (int mi = 0; mi < 3 && !solved; mi++) {
        int mask = masks[mi];
        if (i == 1 && !(mask & 1)) continue;
        long long q[2] = {0, 0};
        bool ok = true;
        for (int r = 0; r < 2; r++) if (mask >> r & 1) {
            if (!canTake(r, i, q[r])) { ok = false; break; }
            if (ch[r].last != 0 && committed[ch[r].last] + q[r] > C[ch[r].last]) { ok = false; break; }
        }
        if (!ok) continue;
        Chain saved[2] = {ch[0], ch[1]};
        int touched[2]; int nt = 0;
        for (int r = 0; r < 2; r++) if (mask >> r & 1) {
            if (ch[r].last != 0) { committed[ch[r].last] += q[r]; touched[nt++] = ch[r].last; }
            ch[r] = {saved[r].last, i};
        }
        dfs(i + 1);
        for (int k = 0; k < nt; k++) { /* undo below via recompute */ }
        // undo commits
        for (int r = 0; r < 2; r++) if (mask >> r & 1) {
            if (saved[r].last != 0) committed[saved[r].last] -= q[r];
        }
        ch[0] = saved[0]; ch[1] = saved[1];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N)) return 0;
    vector<pair<long long,long long>> in(N);
    for (int i = 0; i < N; i++) cin >> in[i].first >> in[i].second;
    sort(in.begin(), in.end());
    S.assign(N + 1, 0); C.assign(N + 1, 0);
    for (int i = 1; i <= N; i++) { S[i] = in[i - 1].first; C[i] = in[i - 1].second; }
    committed.assign(N + 1, 0);
    dfs(1);
    if (!solved) { cout << "Impossible\n"; return 0; }
    for (int r = 0; r < 2; r++) {
        long long L = S[finalCh[r].last];
        long long W = freeCnt[r] * L + S[finalCh[r].prev];
        cout << L << ' ' << W << "\n";
    }
    return 0;
}
