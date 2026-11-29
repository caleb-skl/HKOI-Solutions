#include <bits/stdc++.h>
using namespace std;

// M2544 Strided Clique MSF (file I/O: msf.in / msf.out; stdin/stdout
// are used when msf.in is absent). Each operation makes every pair in
// an arithmetic progression a clique of edges of weight W; find the
// Minimum Spanning Forest weight. Kruskal over the operations in
// increasing W: an operation only needs its consecutive progression
// elements linked (any clique pair is then connected through links of
// weight at most W). For small strides K <= B, a per-(K, residue)
// "next unlinked position" DSU skips links already established, so
// each link is processed once per chain; for large strides the
// progression is short and is scanned directly.

struct DSU {
    vector<int> p, s;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n); s.assign(n, 1); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (s[a] < s[b]) swap(a, b);
        p[b] = a; s[a] += s[b];
        return true;
    }
};

struct Op { int L, R, K; int W; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ifstream fin("msf.in");
    istream &in = fin ? fin : cin;
    ofstream fout;
    if (fin) fout.open("msf.out");
    ostream &out = fin ? fout : cout;
    int N, M;
    if (!(in >> N >> M)) return 0;
    vector<Op> ops(M);
    for (int i = 0; i < M; i++) {
        in >> ops[i].L >> ops[i].R >> ops[i].K >> ops[i].W;
        --ops[i].L; --ops[i].R; // to 0-based
    }
    sort(ops.begin(), ops.end(), [](const Op &a, const Op &b) { return a.W < b.W; });
    DSU dsu(N);
    long long ans = 0;
    const int B = 300;
    // nxt[K] (only for K <= B that occur): nxt[K][x] = next vertex in
    // x's residue chain whose outgoing link is not yet established.
    vector<vector<int>> nxt(B + 1);
    vector<char> hasK(B + 1, 0);
    function<int(int, int)> jump = [&](int K, int x) -> int {
        if (x >= N) return N;
        int &ref = nxt[K][x];
        if (ref == x) return x;
        return ref = jump(K, ref);
    };
    for (const Op &op : ops) {
        int L = op.L, R = op.R, K = op.K;
        long long W = op.W;
        if (K > B) {
            for (int x = L; x + K <= R; x += K)
                if (dsu.unite(x, x + K)) ans += W;
        } else {
            if (!hasK[K]) {
                hasK[K] = 1;
                nxt[K].resize(N);
                iota(nxt[K].begin(), nxt[K].end(), 0);
            }
            int x = jump(K, L);
            while (x + K <= R) {
                if (dsu.unite(x, x + K)) ans += W;
                nxt[K][x] = jump(K, x + K);
                x = nxt[K][x];
            }
        }
    }
    out << ans << "\n";
    return 0;
}
