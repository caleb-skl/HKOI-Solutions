// M24BH Hard Mex Problem
// For each prefix i, each A_j (j <= i) may be kept or incremented
// by 1; maximise the mex of the resulting array.
//
// Value v can be produced exactly by positions with A_j in
// {v-1, v}, so mex >= m iff values 0..m-1 can be matched to
// distinct positions. The greedy that serves values in increasing
// order, always spending the expiring class v-1 first, is optimal
// for this chain graph. Scanning v = 0, 1, 2, ..., let b_v = 1 if
// value v was served from class v itself (else 0): value v is
// servable iff class v-1 has a leftover (c[v-1] - b_{v-1} >= 1)
// or c[v] >= 1, where c is the frequency array of the prefix.
// The answer is the first unservable v.
//
// The scan is a finite transducer with state (b, min(c_prev, 2))
// -- 6 states plus FAIL -- so a segment tree whose nodes store
// the composed transition function of their interval supports a
// point update (appending one A_i changes one leaf) and a
// first-failure search, both in O(log N). A sentinel leaf at
// N+1 (count 0) guarantees the scan fails by then, since covering
// values 0..N+1 would need N+2 positions.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    int L = N + 2;                    // leaves for values 0..N+1
    int SZ = 1;
    while (SZ < L) SZ <<= 1;
    const uint8_t FAIL = 6;
    // fn[node][s] for s in 0..6 (6 = FAIL, sticky)
    vector<array<uint8_t,7>> fn(2 * SZ);
    vector<int> cnt(L, 0);            // frequencies (index N+1 stays 0)
    auto cap2 = [&](int v) { return min(cnt[v], 2); };
    auto leafFn = [&](int v) {
        array<uint8_t,7> f;
        f[6] = FAIL;
        if (v == 0) {
            // Value 0: servable iff c[0] >= 1; then b_0 = 1.
            uint8_t out = (cnt[0] >= 1) ? (uint8_t)(3 + cap2(0)) : FAIL;
            for (int s = 0; s < 6; s++) f[s] = out;
        } else {
            int cc = cap2(v);
            for (int s = 0; s < 6; s++) {
                int b = s / 3, pc = s % 3;
                bool leftover = (pc == 2) || (pc == 1 && b == 0);
                if (leftover) f[s] = (uint8_t)cc;          // state (0, cc)
                else if (cc >= 1) f[s] = (uint8_t)(3 + cc); // state (1, cc)
                else f[s] = FAIL;
            }
        }
        return f;
    };
    for (int v = 0; v < SZ; v++) {
        if (v < L) fn[SZ + v] = leafFn(v);
        else {  // padding leaves: identity (never reached)
            array<uint8_t,7> f;
            for (int s = 0; s < 7; s++) f[s] = (uint8_t)s;
            fn[SZ + v] = f;
        }
    }
    auto compose = [&](const array<uint8_t,7> &L, const array<uint8_t,7> &R) {
        array<uint8_t,7> f;
        for (int s = 0; s < 7; s++) f[s] = R[L[s]];
        return f;
    };
    for (int v = SZ - 1; v >= 1; v--) fn[v] = compose(fn[2 * v], fn[2 * v + 1]);

    string out;
    out.reserve(4 * (size_t)N);
    for (int i = 0; i < N; i++) {
        int a = A[i];
        cnt[a]++;
        // Rebuild leaf a and its ancestors.
        int node = SZ + a;
        fn[node] = leafFn(a);
        for (node >>= 1; node >= 1; node >>= 1) {
            fn[node] = compose(fn[2 * node], fn[2 * node + 1]);
            if (node == 1) break;
        }
        // First failing leaf: descend, tracking the scan state.
        int state = 0;  // dummy start state (leaf 0 ignores it)
        int v = 1;
        while (v < SZ) {
            int left = 2 * v;
            uint8_t s2 = fn[left][state];
            if (s2 != FAIL) { state = s2; v = left + 1; }
            else v = left;
        }
        int ans = v - SZ;
        out += to_string(ans);
        out += (i + 1 == N ? '\n' : ' ');
    }
    cout << out;
    return 0;
}
