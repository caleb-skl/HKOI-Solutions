// M223B Bad-Psycho
// Count simple cycles that (1) have odd length, (2) contain at
// least 3 distinct values A_i, and (3) have all pairwise
// shortest-path distances (measured along the cycle) between
// differently-valued vertices equal to one constant delta.
// Claim: only triangles qualify. Indeed, pick one vertex from
// each of three distinct values on such a cycle of length L.
// Their pairwise cyclic distances are all delta, so the three
// arcs between them each lie in {delta, L - delta} and sum to L;
// an arc of L - delta would force the sum above L, hence all
// arcs equal delta and L = 3 * delta. Any fourth position p:
// if its value differs from all three, it must be at distance
// delta from each, but the only positions at distance delta
// from the first reference vertex are the other two references
// — contradiction. If its value equals the first reference's,
// it must be at distance delta from the second and third
// references, whose distance-delta position sets intersect in
// exactly the first reference — so p is that vertex. Hence
// every value class is a single vertex and L = 3, delta = 1.
// Conversely every triangle with pairwise distinct values
// satisfies all three rules (all distances are 1).
// So the task is counting triangles with pairwise distinct A
// values, done in O(M sqrt M) by degree ordering. Parallel edges
// are deduplicated and self-loops dropped (neither can take part
// in a triangle counted as a vertex set).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    vector<pair<int,int>> edges;
    edges.reserve(M);
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        if (u == v) continue;
        if (u > v) swap(u, v);
        edges.emplace_back(u, v);
    }
    sort(edges.begin(), edges.end());
    edges.erase(unique(edges.begin(), edges.end()), edges.end());
    vector<int> deg(N, 0);
    for (auto &e : edges) { deg[e.first]++; deg[e.second]++; }
    vector<int> rankv(N);
    iota(rankv.begin(), rankv.end(), 0);
    sort(rankv.begin(), rankv.end(), [&](int x, int y) {
        return deg[x] != deg[y] ? deg[x] < deg[y] : x < y;
    });
    vector<int> rnk(N);
    for (int i = 0; i < N; i++) rnk[rankv[i]] = i;
    vector<vector<int>> out(N);
    for (auto &e : edges) {
        int u = e.first, v = e.second;
        if (rnk[u] < rnk[v]) out[u].push_back(v);
        else out[v].push_back(u);
    }
    vector<int> mark(N, 0);
    long long cnt = 0;
    for (int u = 0; u < N; u++) {
        for (int v : out[u]) mark[v] = 1;
        for (int v : out[u]) {
            for (int w : out[v]) if (mark[w]) {
                if (A[u] != A[v] && A[v] != A[w] && A[u] != A[w]) cnt++;
            }
        }
        for (int v : out[u]) mark[v] = 0;
    }
    cout << (cnt % 1000000007LL) << "\n";
    return 0;
}
