// M25C1 Treasure
// Function task: encode N points (coordinates in
// [0, 5*10^8]) into a list of integers in [0, 2*10^9] that
// decode must recover from a shuffled copy, using 4 numbers
// per point (ratio K = 4). The four channels are separated
// by value range:
//   A: x                                    in [0, 500000000]
//   B: y + 500000001                        in [500000001, 1000000001]
//   C: (x + y) mod 499999999 + 1000000002   in [1000000002, 1500000000]
//   D: (x + 1000003*y) mod 499999999 + 1500000001
//                                           in [1500000001, 1999999999]
// The second modular form uses a large multiplier so that
// its values spread out even for tiny coordinates, which
// keeps the candidate graph sparse; a (sum, difference)
// pair of forms, by contrast, admits exact alternative
// pairings on small-coordinate instances.
// decode rebuilds the multisets of x values, y values and
// the two modular channels; a pair (x, y) is a candidate iff
// both modular values occur in the channels, and the points
// are recovered by an exact backtracking matching that
// consumes every channel token exactly as many times as it
// occurs (the true points always form such a matching).
#include <bits/stdc++.h>
using namespace std;

namespace {
const int MODV = 499999999;
const int BASE_B = 500000001;
const int BASE_C = 1000000002;
const int BASE_D = 1500000001;
int modnorm(long long v) {
    long long r = v % MODV;
    if (r < 0) r += MODV;
    return (int)r;
}
}  // namespace

vector<int> encode(vector<pair<int, int>> P) {
    vector<int> E;
    E.reserve(4 * P.size());
    for (auto& pt : P) {
        int x = pt.first, y = pt.second;
        E.push_back(x);
        E.push_back(y + BASE_B);
        E.push_back(modnorm((long long)x + y) + BASE_C);
        E.push_back(modnorm((long long)x + 1000003LL * y) + BASE_D);
    }
    return E;
}

vector<pair<int, int>> decode(vector<int> S) {
    vector<int> xs, ys;
    unordered_map<int, int> cntC, cntD;
    for (int v : S) {
        if (v <= 500000000) xs.push_back(v);
        else if (v <= 1000000001) ys.push_back(v - BASE_B);
        else if (v <= 1500000000) cntC[v - BASE_C]++;
        else cntD[v - BASE_D]++;
    }
    int n = (int)xs.size();
    // Candidate edges between x-instances and y-instances,
    // annotated with the channel tokens they consume.
    struct Edge { int j, c, d; };
    vector<vector<Edge>> adj(n);
    {
        unordered_map<int, vector<int>> yByVal;
        for (int j = 0; j < n; j++) yByVal[ys[j]].push_back(j);
        for (int i = 0; i < n; i++) {
            int x = xs[i];
            for (auto& kv : yByVal) {
                int yv = kv.first;
                int c = modnorm((long long)x + yv);
                int d = modnorm((long long)x + 1000003LL * yv);
                if (cntC.count(c) && cntD.count(d))
                    for (int j : kv.second) adj[i].push_back({j, c, d});
            }
            sort(adj[i].begin(), adj[i].end(),
                 [](const Edge& a, const Edge& b) { return a.j < b.j; });
        }
    }
    // Exact backtracking: assign each x-instance a y-instance
    // so that every C and D token is consumed exactly its
    // multiplicity of times. Choose the most constrained
    // unassigned x-instance at each step.
    vector<int> assign(n, -1);
    vector<char> usedY(n, 0);
    long long budget = 2000000;
    function<bool(int)> bt = [&](int placed) -> bool {
        if (placed == n) return true;
        if (--budget < 0) return false;
        int best = -1, bestCnt = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (assign[i] != -1) continue;
            int cnt = 0;
            for (auto& e : adj[i])
                if (!usedY[e.j] && cntC[e.c] > 0 && cntD[e.d] > 0) cnt++;
            if (cnt < bestCnt) { bestCnt = cnt; best = i; if (cnt == 0) break; }
        }
        if (best == -1 || bestCnt == 0) return false;
        int i = best;
        for (auto& e : adj[i]) {
            if (usedY[e.j] || cntC[e.c] == 0 || cntD[e.d] == 0) continue;
            assign[i] = e.j;
            usedY[e.j] = 1;
            cntC[e.c]--;
            cntD[e.d]--;
            if (bt(placed + 1)) return true;
            assign[i] = -1;
            usedY[e.j] = 0;
            cntC[e.c]++;
            cntD[e.d]++;
            if (budget < 0) return false;
        }
        return false;
    };
    vector<pair<int, int>> out;
    if (bt(0)) {
        for (int i = 0; i < n; i++) out.push_back({xs[i], ys[assign[i]]});
    }
    return out;
}
