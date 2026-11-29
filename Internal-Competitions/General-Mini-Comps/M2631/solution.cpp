#include <bits/stdc++.h>
using namespace std;

// Message Recovery: Alice sends B (length M); Charlie replaces at most K
// entries of B by -1 in place (positions are preserved; there is no
// shuffling); Bob must reconstruct A exactly. Reed-Solomon style parities
// achieve the optimal lengths M = N + K.
//
// K = 1 (V = 2 or 101): append one parity symbol p = (-sum A) mod V, so the
// total of B is 0 mod V; a single erasure is the negated sum of the rest.
//
// K = 2 (V = 101, prime): append two parities so that, with position i
// given the parity-check column (1, i) for i <= 100 and position 101 the
// column (0, 1) (the "point at infinity" of the extended Reed-Solomon
// code), both syndromes vanish: sum B[i] = 0 and sum B[i] * w_i = 0 over
// GF(101). Any two erasures then give a 2x2 linear system with nonzero
// determinant (distinct weights), solved by Bob.

static int mod101(int x) {
    x %= 101;
    return x < 0 ? x + 101 : x;
}
static int inv101(int a) { // a != 0 mod 101
    int r = 1;
    for (int i = 0; i < 99; i++) r = r * a % 101; // Fermat: a^99 = a^{-1}
    return r;
}

vector<int> alice(int K, int V, int N, vector<int> A) {
    vector<int> B = A;
    if (K == 1) {
        long long s = 0;
        for (int x : A) s += x;
        int p = (int)((V - (s % V)) % V);
        B.push_back(p);
        return B;
    }
    // K == 2, V == 101
    int S0 = 0, S1 = 0;
    for (int i = 0; i < N; i++) {
        S0 = (S0 + A[i]) % 101;
        S1 = (S1 + A[i] * i) % 101;
    }
    int p, q;
    if (N <= 99) {
        // p + q = -S0 ; N p + (N+1) q = -S1
        q = mod101(-S1 + N * S0);
        p = mod101(-S0 - q);
    } else { // N == 100: second parity sits at position 101, column (0,1)
        p = mod101(-S0);
        q = mod101(-S1 - 100 * p);
    }
    B.push_back(p);
    B.push_back(q);
    return B;
}

vector<int> bob(int K, int V, int M, vector<int> B) {
    int N = M - K;
    vector<int> erased;
    for (int i = 0; i < M; i++)
        if (B[i] == -1) erased.push_back(i);
    vector<int> A(B.begin(), B.begin() + N);
    if (erased.empty()) return A;
    if (K == 1) {
        int e = erased[0];
        if (e < N) {
            long long s = 0;
            for (int i = 0; i < M; i++)
                if (i != e) s += B[i];
            A[e] = (int)((V - (s % V)) % V);
        }
        return A;
    }
    // K == 2, V == 101. Column of position i: (1, i) for i <= 100, (0, 1) for i == 101.
    auto colA = [&](int i) { return i == 101 ? 0 : 1; };
    auto colB = [&](int i) { return i == 101 ? 1 : i; };
    int T0 = 0, T1 = 0;
    for (int i = 0; i < M; i++) {
        if (B[i] == -1) continue;
        T0 = (T0 + B[i] * colA(i)) % 101;
        T1 = (T1 + B[i] * colB(i)) % 101;
    }
    T0 = mod101(-T0);
    T1 = mod101(-T1);
    if (erased.size() == 1) {
        int e = erased[0];
        int x = colA(e) == 1 ? T0 : T1;
        if (e < N) A[e] = x;
        return A;
    }
    int e1 = erased[0], e2 = erased[1];
    int a1 = colA(e1), b1 = colB(e1), a2 = colA(e2), b2 = colB(e2);
    int det = mod101(a1 * b2 - a2 * b1);
    int x = (T0 * b2 - T1 * a2) % 101;
    int y = (a1 * T1 - b1 * T0) % 101;
    x = mod101(x * inv101(det));
    y = mod101(y * inv101(det));
    if (e1 < N) A[e1] = x;
    if (e2 < N) A[e2] = y;
    return A;
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int K, V, N;
    if (!(cin >> K >> V >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    int E;
    cin >> E;
    vector<int> ep(E);
    for (int i = 0; i < E; i++) cin >> ep[i];
    vector<int> B = alice(K, V, N, A);
    for (int i = 0; i < (int)B.size(); i++) {
        if (i) cout << ' ';
        cout << B[i];
    }
    cout << "\n";
    vector<int> Bm = B;
    for (int e : ep) Bm[e] = -1;
    vector<int> C = bob(K, V, (int)B.size(), Bm);
    for (int i = 0; i < N; i++) {
        if (i) cout << ' ';
        cout << C[i];
    }
    cout << "\n";
    return 0;
}
#endif
