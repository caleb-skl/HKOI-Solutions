// M24BF From Programming with Love
// Each of the N lines (N <= 26, |S_i| <= 50) must be turned, by
// insertions and deletions only, into "int " + name + ";" with a
// non-empty lowercase name, and the names must be pairwise
// distinct. Minimise the total number of operations.
//
// Method. For one line, cost(w) = |S| + |T| - 2*LCS(S, T) with
// T = "int " + w + ";". A small automaton DP over S (states: how
// much of "int " is matched -- target characters may be skipped
// freely --, in-name, ';' matched, plus a has-name flag) gives the
// line's minimum cost and its optimal score. The names a line can
// use in an optimal global assignment are then pinned down:
//  * If the no-name-letter case achieves the minimum, every single
//    letter is an optimal name, so any N letters serve.
//  * Otherwise the optimal names are exactly the name strings
//    emitted by optimal paths of the automaton DP; they are
//    enumerated as distinct strings (capped at N) by a memoised
//    walk of the optimal-edge DAG. If there are m < N of them, we
//    add one-letter extensions of an optimal name (each costs
//    exactly mincost + 1: appending a letter changes a cost by
//    +-1, and -1 would contradict optimality).
//  In both cases the kept set K_i (N names) satisfies: every name
//  outside K_i has at least N kept names no more expensive, so an
//  exchange argument shows some optimal assignment uses only kept
//  names. A min-cost bipartite matching (min-cost max-flow) over
//  the kept sets finishes.
#include <bits/stdc++.h>
using namespace std;

static int lcsStr(const string &a, const string &b) {
    vector<int> dp(b.size() + 1, 0), ndp(b.size() + 1, 0);
    for (char ca : a) {
        fill(ndp.begin(), ndp.end(), 0);
        for (size_t j = 0; j < b.size(); j++) {
            if (ca == b[j]) ndp[j + 1] = dp[j] + 1;
            else ndp[j + 1] = max(ndp[j], dp[j + 1]);
        }
        dp.swap(ndp);
    }
    return dp[b.size()];
}
static int costOf(const string &S, const string &w) {
    string T = "int " + w + ";";
    return (int)S.size() + (int)T.size() - 2 * lcsStr(S, T);
}

// Forward automaton DP; returns {costWithName, costNoName}
// (INT_MAX when a case is impossible). Score of an alignment:
// +2 per matched "int " character, +1 per matched name letter,
// +2 for the matched ';'; cost = n + 5 - score (name letters
// matched) or n + 6 - score (none matched, one letter inserted).
static pair<int,int> forwardCosts(const string &S) {
    const string pre = "int ";
    int n = (int)S.size();
    const int NEG = -1e9;
    int dp[7][2], ndp[7][2];
    for (int s = 0; s < 7; s++) dp[s][0] = dp[s][1] = NEG;
    dp[0][0] = 0;
    auto closeOver = [&](int d[7][2]) {
        for (int k = 0; k < 4; k++)
            for (int hn = 0; hn < 2; hn++)
                d[k + 1][hn] = max(d[k + 1][hn], d[k][hn]);
    };
    for (char c : S) {
        closeOver(dp);
        for (int s = 0; s < 7; s++) ndp[s][0] = dp[s][0], ndp[s][1] = dp[s][1];
        for (int st = 0; st <= 6; st++) {
            for (int hn = 0; hn < 2; hn++) {
                int cur = dp[st][hn];
                if (cur == NEG) continue;
                if (st < 4 && c == pre[st])
                    ndp[st + 1][hn] = max(ndp[st + 1][hn], cur + 2);
                if (st <= 4 && c >= 'a' && c <= 'z')
                    ndp[5][1] = max(ndp[5][1], cur + 1);
                if (st <= 4 && c == ';')
                    ndp[6][hn] = max(ndp[6][hn], cur + 2);
                if (st == 5) {
                    if (c >= 'a' && c <= 'z') ndp[5][1] = max(ndp[5][1], cur + 1);
                    if (c == ';') ndp[6][1] = max(ndp[6][1], cur + 2);
                }
            }
        }
        memcpy(dp, ndp, sizeof(dp));
    }
    int bestNoName = NEG;
    for (int st = 0; st <= 6; st++) bestNoName = max(bestNoName, dp[st][0]);
    int costNoName = (bestNoName == NEG) ? INT_MAX : n + 6 - bestNoName;
    int bestWithName = max(dp[5][1], dp[6][1]);
    int costWithName = (bestWithName == NEG) ? INT_MAX : n + 5 - bestWithName;
    return {costWithName, costNoName};
}

// Enumerate the distinct optimal name strings (at most K) for the
// with-name case, via the backward DP over the same automaton.
static vector<string> optimalNames(const string &S, int targetScore, int K) {
    const string pre = "int ";
    int n = (int)S.size();
    const int NEG = -1e9;
    // best[i][st][hn]: max future score from S[i..] in state st.
    static int best[55][7][2];
    for (int st = 0; st < 7; st++) { best[n][st][0] = NEG; best[n][st][1] = 0; }
    for (int i = n - 1; i >= 0; i--) {
        char c = S[i];
        // raw transitions consuming S[i], from each state
        int raw[7][2];
        for (int st = 0; st < 7; st++) {
            for (int hn = 0; hn < 2; hn++) {
                int v = best[i + 1][st][hn];  // skip S[i]
                if (st < 4 && c == pre[st]) v = max(v, best[i + 1][st + 1][hn] == NEG ? NEG : best[i + 1][st + 1][hn] + 2);
                if (st <= 4 && c >= 'a' && c <= 'z') v = max(v, best[i + 1][5][1] == NEG ? NEG : best[i + 1][5][1] + 1);
                if (st <= 4 && c == ';') v = max(v, best[i + 1][6][hn] == NEG ? NEG : best[i + 1][6][hn] + 2);
                if (st == 5) {
                    if (c >= 'a' && c <= 'z') v = max(v, best[i + 1][5][1] == NEG ? NEG : best[i + 1][5][1] + 1);
                    if (c == ';') v = max(v, best[i + 1][6][1] == NEG ? NEG : best[i + 1][6][1] + 2);
                }
                raw[st][hn] = v;
            }
        }
        // closure at position i: best[i][st] = max(raw[st], best[i][st+1])
        for (int hn = 0; hn < 2; hn++) {
            best[i][6][hn] = raw[6][hn];
            for (int st = 5; st >= 0; st--) best[i][st][hn] = max(raw[st][hn], best[i][st + 1][hn]);
        }
    }
    // Memoised enumeration of distinct emitted strings on optimal
    // paths. F(i, st, hn) = set of suffix name strings.
    static vector<string> memo[55][7][2];
    static bool memoDone[55][7][2];
    for (int i = 0; i <= n; i++) for (int st = 0; st < 7; st++) for (int hn = 0; hn < 2; hn++) memoDone[i][st][hn] = false;
    function<const vector<string>&(int,int,int)> F = [&](int i, int st, int hn) -> const vector<string>& {
        if (memoDone[i][st][hn]) return memo[i][st][hn];
        memoDone[i][st][hn] = true;
        vector<string> &out = memo[i][st][hn];
        if (best[i][st][hn] == NEG) return out;
        if (i == n) { if (hn == 1) out.push_back(""); return out; }
        char c = S[i];
        set<string> acc;
        auto addAll = [&](const vector<string> &v, const string &prefix) {
            for (auto &s : v) { acc.insert(prefix + s); if ((int)acc.size() >= K) return; }
        };
        // closure edge st -> st+1 (same i), score 0
        if (st < 4 && best[i][st + 1][hn] == best[i][st][hn])
            addAll(F(i, st + 1, hn), "");
        // transitions consuming S[i]; an edge is optimal when
        // score + best[next] == best[i][st][hn] -- but best[i] here
        // already includes the closure max, so compare against the
        // raw value for this state: recompute rawBest below.
        // (We stored only the closed values; the raw value for
        // (st, hn) equals max over consuming edges and the skip.)
        int cur = best[i][st][hn];
        // skip edge
        if (best[i + 1][st][hn] == cur) addAll(F(i + 1, st, hn), "");
        if ((int)acc.size() < K && st < 4 && c == pre[st] && best[i + 1][st + 1][hn] != NEG && best[i + 1][st + 1][hn] + 2 == cur)
            addAll(F(i + 1, st + 1, hn), "");
        if ((int)acc.size() < K && st <= 4 && c >= 'a' && c <= 'z' && best[i + 1][5][1] != NEG && best[i + 1][5][1] + 1 == cur)
            addAll(F(i + 1, 5, 1), string(1, c));
        if ((int)acc.size() < K && st <= 4 && c == ';' && best[i + 1][6][hn] != NEG && best[i + 1][6][hn] + 2 == cur)
            addAll(F(i + 1, 6, hn), "");
        if ((int)acc.size() < K && st == 5) {
            if (c >= 'a' && c <= 'z' && best[i + 1][5][1] != NEG && best[i + 1][5][1] + 1 == cur)
                addAll(F(i + 1, 5, 1), string(1, c));
            if (c == ';' && best[i + 1][6][1] != NEG && best[i + 1][6][1] + 2 == cur)
                addAll(F(i + 1, 6, 1), "");
        }
        out.assign(acc.begin(), acc.end());
        return out;
    };
    if (best[0][0][0] != targetScore) return {};
    return F(0, 0, 0);
}

struct NameCost { string name; int cost; };

// The kept set of K names for one line (see the header comment).
static vector<NameCost> keptNames(const string &S, int K) {
    auto [costWithName, costNoName] = forwardCosts(S);
    int mincost = min(costWithName, costNoName);
    vector<NameCost> out;
    if (costNoName == mincost) {
        // Every single letter is optimal.
        for (char c = 'a'; c <= 'z' && (int)out.size() < K; c++)
            out.push_back({string(1, c), costOf(S, string(1, c))});
        return out;
    }
    int targetScore = (int)S.size() + 5 - costWithName;
    vector<string> opt = optimalNames(S, targetScore, K);
    set<string> seen;
    for (auto &w : opt) {
        if (seen.insert(w).second) out.push_back({w, costOf(S, w)});
        if ((int)out.size() >= K) return out;
    }
    // m = |opt| < K optimal names; fill with one-letter extensions
    // of an optimal name (cost exactly mincost + 1).
    string w0 = opt.empty() ? "a" : opt[0];
    for (char c = 'a'; c <= 'z' && (int)out.size() < K; c++) {
        string w = w0 + c;
        if (seen.insert(w).second) out.push_back({w, costOf(S, w)});
    }
    // In the unlikely event extensions collide with optimal names
    // heavily, fall back to extensions of extensions.
    for (char c = 'a'; c <= 'z' && (int)out.size() < K; c++) {
        string w = w0 + "a" + c;
        if (seen.insert(w).second) out.push_back({w, costOf(S, w)});
    }
    return out;
}

// Min-cost max-flow (successive shortest paths with potentials).
struct MCMF {
    struct Edge { int to, rev, cap; int cost; };
    int N;
    vector<vector<Edge>> g;
    MCMF(int n) : N(n), g(n) {}
    void addEdge(int u, int v, int cap, int cost) {
        g[u].push_back({v, (int)g[v].size(), cap, cost});
        g[v].push_back({u, (int)g[u].size() - 1, 0, -cost});
    }
    int flow(int s, int t, int maxf) {
        const int INF = 1e9;
        int res = 0, f = 0;
        vector<int> pot(N, 0), dist(N), pv(N), pe(N);
        while (f < maxf) {
            fill(dist.begin(), dist.end(), INF);
            dist[s] = 0;
            using pii = pair<int,int>;
            priority_queue<pii, vector<pii>, greater<pii>> pq;
            pq.push({0, s});
            while (!pq.empty()) {
                auto [d, u] = pq.top(); pq.pop();
                if (d != dist[u]) continue;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    Edge &e = g[u][i];
                    if (!e.cap) continue;
                    int nd = d + e.cost + pot[u] - pot[e.to];
                    if (nd < dist[e.to]) { dist[e.to] = nd; pv[e.to] = u; pe[e.to] = i; pq.push({nd, e.to}); }
                }
            }
            if (dist[t] == INF) break;
            for (int i = 0; i < N; i++) if (dist[i] < INF) pot[i] += dist[i];
            int add = maxf - f, v = t;
            while (v != s) { add = min(add, g[pv[v]][pe[v]].cap); v = pv[v]; }
            v = t;
            while (v != s) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= add; g[v][e.rev].cap += add;
                res += add * e.cost;
                v = pv[v];
            }
            f += add;
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string line;
    getline(cin, line);
    vector<string> S(N);
    for (int i = 0; i < N; i++) getline(cin, S[i]);
    vector<vector<NameCost>> per(N);
    unordered_map<string,int> id;
    vector<string> names;
    for (int i = 0; i < N; i++) {
        per[i] = keptNames(S[i], N);
        for (auto &nc : per[i]) {
            if (!id.count(nc.name)) { id[nc.name] = (int)names.size(); names.push_back(nc.name); }
        }
    }
    int V = 2 + N + (int)names.size();
    int SRC = 0, SNK = V - 1;
    MCMF mf(V);
    for (int i = 0; i < N; i++) mf.addEdge(SRC, 1 + i, 1, 0);
    for (int j = 0; j < (int)names.size(); j++) mf.addEdge(1 + N + j, SNK, 1, 0);
    for (int i = 0; i < N; i++)
        for (auto &nc : per[i]) mf.addEdge(1 + i, 1 + N + id[nc.name], 1, nc.cost);
    int ans = mf.flow(SRC, SNK, N);
    cout << ans << "\n";
    return 0;
}
