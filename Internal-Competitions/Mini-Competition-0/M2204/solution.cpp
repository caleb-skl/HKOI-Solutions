// M2204 Idle
// The character cycles through the current command string
// on a torus; a type-1 event restarts it with a new string
// from the next move, a type-2 event is a gift checked
// against the position at its time.  Between events the
// motion is fast-forwarded: finish the current pass, then
// whole cycles (only cycles mod N resp. mod M times the
// per-cycle displacement matter), then a partial pass, all
// from precomputed prefix displacements of each string.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

struct Cmd {
    string s;
    vector<int> preR, preC; // prefix displacements, size L+1
    int dr = 0, dc = 0;     // per-cycle displacement
    int L() const { return (int)s.size(); }
    void build() {
        preR.assign(L() + 1, 0);
        preC.assign(L() + 1, 0);
        for (int i = 0; i < L(); i++) {
            preR[i + 1] = preR[i];
            preC[i + 1] = preC[i];
            switch (s[i]) {
                case 'U': preR[i + 1]--; break;
                case 'D': preR[i + 1]++; break;
                case 'L': preC[i + 1]--; break;
                case 'R': preC[i + 1]++; break;
            }
        }
        dr = preR[L()];
        dc = preC[L()];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int64 N, M, TE;
    if (!(cin >> N >> M >> TE)) return 0;
    int64 r, c;
    cin >> r >> c;
    string SS;
    cin >> SS;
    Cmd cur;
    cur.s = SS;
    cur.build();
    int offset = 0; // chars of cur already executed in the current pass
    auto advance = [&](int64 dt) {
        if (dt <= 0) return;
        int L = cur.L();
        int64 rem = L - offset;
        if (dt < rem) {
            r += cur.preR[offset + dt] - cur.preR[offset];
            c += cur.preC[offset + dt] - cur.preC[offset];
            offset += (int)dt;
            r %= N; if (r < 0) r += N;
            c %= M; if (c < 0) c += M;
            return;
        }
        // finish current pass
        r += cur.dr - cur.preR[offset];
        c += cur.dc - cur.preC[offset];
        dt -= rem;
        offset = 0;
        int64 cycles = dt / L;
        int64 part = dt % L;
        // apply cycles * (dr, dc) modulo (N, M) using i128
        r = (r + (int64)((i128)(cycles % N) * ((cur.dr % N + N) % N) % N)) % N;
        c = (c + (int64)((i128)(cycles % M) * ((cur.dc % M + M) % M) % M)) % M;
        r += cur.preR[part];
        c += cur.preC[part];
        offset = (int)part;
        r %= N; if (r < 0) r += N;
        c %= M; if (c < 0) c += M;
    };
    int Q;
    cin >> Q;
    int64 ct = 0, points = 0;
    for (int i = 0; i < Q; i++) {
        int q;
        int64 T;
        cin >> q >> T;
        advance(T - ct);
        ct = T;
        if (q == 1) {
            string ns;
            cin >> ns;
            cur.s = ns;
            cur.build();
            offset = 0;
        } else {
            int64 Ri, Ci, Pi;
            cin >> Ri >> Ci >> Pi;
            if (r == Ri && c == Ci) points += Pi;
        }
    }
    advance(TE - ct);
    cout << r << ' ' << c << "\n" << points << "\n";
    return 0;
}
