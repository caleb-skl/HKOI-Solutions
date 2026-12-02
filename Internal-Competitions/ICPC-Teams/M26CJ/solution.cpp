// M26CJ Jury's Ambitious Proposal
// Each problem goes to at most one contest (or stays unassigned).
// Contest j must receive A_j problems with |A_j - F_j| <= R_j and
// contributes C * |A_j - F_j| to the cost. This is a min-cost flow:
//   source -> problem i (cap 1, cost 0)
//   problem i -> contest j (cap 1, cost P_ij)
//   problem i -> sink (cap 1, cost 0)          [unassigned]
//   contest j -> sink, three parallel segments for the units
//     k = 1..L_j (L_j = F_j - R_j):  cost -C - BIG   (mandatory)
//     k = L_j+1..F_j:                cost -C
//     k = F_j+1..F_j+R_j:            cost +C
// The contest segments telescope: sending A_j units costs
// C*|A_j - F_j| - C*F_j - BIG*min(A_j, L_j). The huge BIG forces
// every mandatory unit to be saturated whenever that is possible
// (all genuine costs are <= ~1.2e7 in absolute value), so after
// the flow, A_j < L_j for some j iff the case is infeasible.
// True cost = flow cost + sum_j (C*F_j + BIG*L_j).
#include <bits/stdc++.h>
using namespace std;

struct MCMF {
    struct Edge { int to, rev, cap; long long cost; };
    int N;
    vector<vector<Edge>> G;
    MCMF(int n = 0) { init(n); }
    void init(int n) { N = n; G.assign(N, {}); }
    // returns index of the forward edge in G[u]
    int addEdge(int u, int v, int cap, long long cost) {
        Edge a{v, (int)G[v].size(), cap, cost};
        Edge b{u, (int)G[u].size(), 0, -cost};
        int idx = (int)G[u].size();
        G[u].push_back(a);
        G[v].push_back(b);
        return idx;
    }
    // successive shortest paths (SPFA each round; graph is small)
    pair<int, long long> minCostFlow(int s, int t, int maxf) {
        const long long INF = (1LL << 60);
        long long cost = 0;
        int flow = 0;
        vector<long long> dist(N);
        vector<int> pv(N), pe(N);
        while (flow < maxf) {
            fill(dist.begin(), dist.end(), INF);
            vector<char> inq(N, 0);
            queue<int> q;
            dist[s] = 0; q.push(s); inq[s] = 1;
            while (!q.empty()) {
                int u = q.front(); q.pop(); inq[u] = 0;
                for (int i = 0; i < (int)G[u].size(); i++) {
                    Edge &e = G[u][i];
                    if (e.cap > 0 && dist[e.to] > dist[u] + e.cost) {
                        dist[e.to] = dist[u] + e.cost;
                        pv[e.to] = u; pe[e.to] = i;
                        if (!inq[e.to]) { q.push(e.to); inq[e.to] = 1; }
                    }
                }
            }
            if (dist[t] == INF) break;
            int add = maxf - flow;
            for (int v = t; v != s; v = pv[v]) add = min(add, G[pv[v]][pe[v]].cap);
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = G[pv[v]][pe[v]];
                e.cap -= add;
                G[v][e.rev].cap += add;
            }
            flow += add;
            cost += (long long)add * dist[t];
        }
        return {flow, cost};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long long BIG = (long long)4e12;

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N, M;
        long long C;
        cin >> N >> M >> C;
        vector<int> F(M), R(M);
        for (int j = 0; j < M; j++) cin >> F[j] >> R[j];
        vector<vector<long long>> P(N, vector<long long>(M));
        for (int i = 0; i < N; i++)
            for (int j = 0; j < M; j++) cin >> P[i][j];

        int SRC = 0;
        int prob0 = 1;              // problems: 1..N
        int cont0 = 1 + N;          // contests: cont0..cont0+M-1
        int SNK = 1 + N + M;
        MCMF mf(SNK + 1);
        for (int i = 0; i < N; i++) mf.addEdge(SRC, prob0 + i, 1, 0);
        vector<vector<int>> edgeIdx(N, vector<int>(M, -1));
        for (int i = 0; i < N; i++)
            for (int j = 0; j < M; j++)
                edgeIdx[i][j] = mf.addEdge(prob0 + i, cont0 + j, 1, P[i][j]);
        for (int i = 0; i < N; i++) mf.addEdge(prob0 + i, SNK, 1, 0);
        long long corr = 0;
        for (int j = 0; j < M; j++) {
            int L = F[j] - R[j];
            if (L > 0) mf.addEdge(cont0 + j, SNK, L, -C - BIG);
            if (R[j] > 0) mf.addEdge(cont0 + j, SNK, R[j], -C);
            if (R[j] > 0) mf.addEdge(cont0 + j, SNK, R[j], +C);
            corr += C * (long long)F[j] + BIG * (long long)L;
        }
        auto [flow, cost] = mf.minCostFlow(SRC, SNK, N);
        vector<int> assign(N, 0);
        vector<int> A(M, 0);
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                const auto &e = mf.G[prob0 + i][edgeIdx[i][j]];
                if (e.cap == 0) { assign[i] = j + 1; A[j]++; }
            }
        }
        bool feasible = (flow == N);
        for (int j = 0; j < M; j++) {
            if (A[j] < F[j] - R[j] || A[j] > F[j] + R[j]) feasible = false;
        }
        if (!feasible) {
            cout << "CALL FOR TASKS\n";
        } else {
            cout << "my job is done :)\n";
            cout << (cost + corr) << "\n";
            for (int i = 0; i < N; i++) {
                if (i) cout << ' ';
                cout << assign[i];
            }
            cout << "\n";
        }
    }
    return 0;
}
