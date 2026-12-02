#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, r;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        p.resize(n);
        r.assign(n, 0);
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;
    struct Road { int a, b; long long c; };
    vector<Road> roads(M);
    DSU dsu(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        long long C;
        cin >> A >> B >> C;
        --A; --B;
        roads[i] = {A, B, C};
        dsu.unite(A, B);
    }
    vector<long long> compVal(N, 0);
    long long bestSingle = 0;
    for (auto &rd : roads) compVal[dsu.find(rd.a)] += rd.c;
    for (int i = 0; i < N; i++) bestSingle = max(bestSingle, compVal[i]);

    struct Portal { int u, v; long long p; }; // component indices (compressed)
    vector<Portal> portals;
    vector<int> involved;
    for (int i = 0; i < K; i++) {
        int D, E;
        long long P;
        cin >> D >> E >> P;
        --D; --E;
        int ru = dsu.find(D), rv = dsu.find(E);
        if (ru == rv) continue; // portal inside one component: never useful
        portals.push_back({ru, rv, P});
        involved.push_back(ru);
        involved.push_back(rv);
    }
    sort(involved.begin(), involved.end());
    involved.erase(unique(involved.begin(), involved.end()), involved.end());
    int T = (int)involved.size();
    for (auto &po : portals) {
        po.u = lower_bound(involved.begin(), involved.end(), po.u) - involved.begin();
        po.v = lower_bound(involved.begin(), involved.end(), po.v) - involved.begin();
    }
    int E = (int)portals.size();
    long long answer = bestSingle;
    vector<int> par(T);
    vector<long long> nodeSum(T), edgeSum(T);
    // Enumerate subsets of portals (E <= K <= 16). For each subset,
    // every connected group it forms yields profit
    // (sum of component values) - (sum of unlock costs); she takes
    // the best single group, since her trip is one connected walk.
    for (int mask = 1; mask < (1 << E); mask++) {
        iota(par.begin(), par.end(), 0);
        function<int(int)> find = [&](int x) {
            return par[x] == x ? x : par[x] = find(par[x]);
        };
        for (int i = 0; i < T; i++) nodeSum[i] = compVal[involved[i]];
        fill(edgeSum.begin(), edgeSum.end(), 0);
        for (int e = 0; e < E; e++)
            if (mask >> e & 1) {
                int ru = find(portals[e].u), rv = find(portals[e].v);
                edgeSum[ru] += portals[e].p;
                if (ru != rv) {
                    par[rv] = ru;
                    nodeSum[ru] += nodeSum[rv];
                    edgeSum[ru] += edgeSum[rv];
                }
            }
        for (int i = 0; i < T; i++)
            if (find(i) == i)
                answer = max(answer, nodeSum[i] - edgeSum[i]);
    }
    cout << answer << "\n";
    return 0;
}
