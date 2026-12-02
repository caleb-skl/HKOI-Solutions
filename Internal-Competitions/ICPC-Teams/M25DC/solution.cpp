// M25DC Almost Equal Subarray
// A[S..S+L-1] and A[T..T+L-1] differ by a constant throughout iff
// their difference sequences agree: with D[i] = A[i+1] - A[i], the
// query is equality of the substrings D[S..S+L-2] and D[T..T+L-2]
// (empty when L = 1, always Yes). Answered with double rolling
// hashes over D.
#include <bits/stdc++.h>
using namespace std;

struct Hasher {
    long long mod, base;
    vector<long long> pw, h;
    Hasher() {}
    Hasher(const vector<long long> &v, long long mod_, long long base_)
        : mod(mod_), base(base_) {
        int n = (int)v.size();
        pw.assign(n + 1, 0); h.assign(n + 1, 0);
        pw[0] = 1;
        for (int i = 0; i < n; i++) {
            pw[i + 1] = pw[i] * base % mod;
            long long val = (v[i] % mod + mod) % mod;
            h[i + 1] = (h[i] * base + val) % mod;
        }
    }
    // hash of v[l..r] inclusive, 0-indexed
    long long get(int l, int r) const {
        if (l > r) return 0;
        long long res = h[r + 1] - h[l] * pw[r - l + 1] % mod;
        return (res + mod) % mod;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    vector<long long> D;
    for (int i = 0; i + 1 < N; i++) D.push_back(A[i + 1] - A[i]);
    Hasher h1(D, 1000000007LL, 127), h2(D, 1000000009LL, 131);
    while (Q--) {
        int S, T, L;
        cin >> S >> T >> L;
        --S; --T;
        bool ok = true;
        if (L > 1) {
            int l1 = S, r1 = S + L - 2, l2 = T, r2 = T + L - 2;
            ok = h1.get(l1, r1) == h1.get(l2, r2) && h2.get(l1, r1) == h2.get(l2, r2);
        }
        cout << (ok ? "Yes\n" : "No\n");
    }
    return 0;
}
