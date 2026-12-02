// M1861 Road Service -- heuristic solver v3 (output-only task).
// Usage: solve3 <seconds> <seed> [initfile]
// Phase 1 (skipped when initfile is given): greedy portal-pair
//   construction with sampled screening + exact verification.
// Phase 2: simulated annealing / hill climbing on the exact total
//   distance W.  Neighbours of a node are its tree neighbours (flat
//   arrays) plus its added-edge partners (small per-node lists), so
//   a trial move touches O(1) state and each evaluation is a pure
//   BFS sweep.  Moves: swap an added edge for a portal/random pair,
//   relocate one endpoint, or slide an endpoint along a tree edge.
#include <bits/stdc++.h>
using namespace std;

int N, K;
long long W0;
vector<pair<int, int>> treeEdges;
vector<char> isTreeEdge;
// flat tree adjacency
vector<int> tOff, tNbr;
vector<vector<int>> baseAdj;

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> K >> W0)) return 0;
    baseAdj.assign(N, {});
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        baseAdj[a].push_back(b);
        baseAdj[b].push_back(a);
        treeEdges.push_back({a, b});
    }
    double timeBudget = argc > 1 ? atof(argv[1]) : 60.0;
    auto t0 = chrono::steady_clock::now();
    auto elapsed = [&]() {
        return chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    };
    mt19937 rng(argc > 2 ? atoi(argv[2]) : 12345);
    isTreeEdge.assign((size_t)N * N, 0);
    for (auto& e : treeEdges) {
        isTreeEdge[(size_t)e.first * N + e.second] = 1;
        isTreeEdge[(size_t)e.second * N + e.first] = 1;
    }
    tOff.assign(N + 1, 0);
    for (int i = 0; i < N; i++) tOff[i + 1] = tOff[i] + (int)baseAdj[i].size();
    tNbr.assign(N - 1 > 0 ? 2 * (N - 1) : 0, 0);
    for (int i = 0; i < N; i++)
        copy(baseAdj[i].begin(), baseAdj[i].end(), tNbr.begin() + tOff[i]);

    // ---------- state: added edges + partner lists ----------
    vector<pair<int, int>> added;
    vector<vector<int>> partners(N);
    vector<char> inAdded((size_t)N * N, 0);
    auto linkEdge = [&](int u, int v) {
        partners[u].push_back(v);
        partners[v].push_back(u);
        inAdded[(size_t)u * N + v] = inAdded[(size_t)v * N + u] = 1;
    };
    auto unlinkEdge = [&](int u, int v) {
        auto& pu = partners[u];
        pu.erase(find(pu.begin(), pu.end(), v));
        auto& pv = partners[v];
        pv.erase(find(pv.begin(), pv.end(), u));
        inAdded[(size_t)u * N + v] = inAdded[(size_t)v * N + u] = 0;
    };
    vector<int> ds(N), vis(N, 0), q(N);
    int stamp = 0;
    auto evalW = [&]() -> long long {
        long long total = 0;
        for (int s = 0; s < N; s++) {
            stamp++;
            int qh = 0, qt = 0;
            q[qt++] = s;
            vis[s] = stamp;
            ds[s] = 0;
            while (qh < qt) {
                int x = q[qh++];
                int nd = ds[x] + 1;
                for (int t = tOff[x]; t < tOff[x + 1]; t++) {
                    int y = tNbr[t];
                    if (vis[y] != stamp) {
                        vis[y] = stamp; ds[y] = nd; total += nd; q[qt++] = y;
                    }
                }
                for (int y : partners[x]) {
                    if (vis[y] != stamp) {
                        vis[y] = stamp; ds[y] = nd; total += nd; q[qt++] = y;
                    }
                }
            }
        }
        return total / 2;
    };

    // ---------- portals (from tree distances) ----------
    vector<int> distFlat;
    {
        // APSP of the tree via BFS per source into a matrix
        distFlat.assign((size_t)N * N, -1);
        vector<int> qq(N);
        for (int s = 0; s < N; s++) {
            int qh = 0, qt = 0;
            qq[qt++] = s;
            distFlat[(size_t)s * N + s] = 0;
            while (qh < qt) {
                int x = qq[qh++];
                for (int t = tOff[x]; t < tOff[x + 1]; t++) {
                    int y = tNbr[t];
                    if (distFlat[(size_t)s * N + y] < 0) {
                        distFlat[(size_t)s * N + y] = distFlat[(size_t)s * N + x] + 1;
                        qq[qt++] = y;
                    }
                }
            }
        }
    }
    vector<long long> distSum(N, 0);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) distSum[i] += distFlat[(size_t)i * N + j];
    vector<int> byCent(N);
    iota(byCent.begin(), byCent.end(), 0);
    sort(byCent.begin(), byCent.end(), [&](int a, int b) { return distSum[a] < distSum[b]; });
    vector<int> portals;
    vector<char> inPortal(N, 0);
    auto addPortal = [&](int x) {
        if (!inPortal[x]) { inPortal[x] = 1; portals.push_back(x); }
    };
    vector<int> leaves;
    for (int i = 0; i < N; i++) if ((int)baseAdj[i].size() == 1) leaves.push_back(i);
    if (N <= 60) {
        for (int i = 0; i < N; i++) addPortal(i);
    } else {
        for (int i = 0; i < 40 && i < N; i++) addPortal(byCent[i]);
        int far = 0;
        for (int i = 0; i < N; i++) if (distFlat[i] > distFlat[far]) far = i;
        int far2 = 0;
        for (int i = 0; i < N; i++) if (distFlat[(size_t)far * N + i] > distFlat[(size_t)far * N + far2]) far2 = i;
        addPortal(far); addPortal(far2);
        vector<int> lv = leaves;
        shuffle(lv.begin(), lv.end(), rng);
        for (int i = 0; i < 70 && i < (int)lv.size(); i++) addPortal(lv[i]);
        for (int i = 0; i < 16; i++) addPortal(rng() % N);
    }

    bool seeded = argc > 3;
    if (seeded) {
        ifstream in(argv[3]);
        int u, v;
        while (in >> u >> v) {
            --u; --v;
            added.push_back({min(u, v), max(u, v)});
            linkEdge(u, v);
        }
    } else {
        // ---------- phase 1: greedy ----------
        vector<pair<int, int>> candPairs;
        for (size_t i = 0; i < portals.size(); i++)
            for (size_t j = i + 1; j < portals.size(); j++)
                candPairs.push_back({portals[i], portals[j]});
        vector<pair<int, int>> sample;
        if (N > 60)
            for (int i = 0; i < 1536; i++) {
                int x = rng() % N, y = rng() % N;
                if (x != y) sample.push_back({x, y});
            }
        auto gainExact = [&](int u, int v) -> long long {
            long long g = 0;
            for (int x = 0; x < N; x++) {
                int dxu = distFlat[(size_t)x * N + u], dxv = distFlat[(size_t)x * N + v];
                for (int y = x + 1; y < N; y++) {
                    int cur = distFlat[(size_t)x * N + y];
                    int alt = min(dxu + 1 + distFlat[(size_t)v * N + y], dxv + 1 + distFlat[(size_t)u * N + y]);
                    if (alt < cur) g += cur - alt;
                }
            }
            return g;
        };
        auto applyAdd = [&](int u, int v) {
            for (int x = 0; x < N; x++)
                for (int y = 0; y < N; y++) {
                    size_t xy = (size_t)x * N + y;
                    int alt = min(distFlat[(size_t)x * N + u] + 1 + distFlat[(size_t)v * N + y],
                                  distFlat[(size_t)x * N + v] + 1 + distFlat[(size_t)u * N + y]);
                    if (alt < distFlat[xy]) distFlat[xy] = alt;
                }
        };
        vector<pair<long long, pair<int, int>>> scored;
        for (int step = 0; step < K; step++) {
            scored.clear();
            for (auto& cp : candPairs) {
                int u = cp.first, v = cp.second;
                if (isTreeEdge[(size_t)u * N + v] || inAdded[(size_t)u * N + v]) continue;
                long long g;
                if (N <= 60) {
                    g = gainExact(u, v);
                } else {
                    g = 0;
                    for (auto& pr : sample) {
                        int x = pr.first, y = pr.second;
                        int cur = distFlat[(size_t)x * N + y];
                        int alt = min(distFlat[(size_t)x * N + u] + 1 + distFlat[(size_t)v * N + y],
                                      distFlat[(size_t)x * N + v] + 1 + distFlat[(size_t)u * N + y]);
                        if (alt < cur) g += cur - alt;
                    }
                }
                scored.push_back({g, cp});
            }
            if (scored.empty()) break;
            int take = min<int>((int)scored.size(), N <= 60 ? 1 : 12);
            nth_element(scored.begin(), scored.begin() + take - 1, scored.end(),
                        [](auto& a, auto& b) { return a.first > b.first; });
            long long bestG = -1;
            pair<int, int> bestP = scored[0].second;
            for (int i = 0; i < take; i++) {
                long long g = (N <= 60) ? scored[i].first : gainExact(scored[i].second.first, scored[i].second.second);
                if (g > bestG) { bestG = g; bestP = scored[i].second; }
            }
            applyAdd(bestP.first, bestP.second);
            added.push_back(bestP);
            linkEdge(bestP.first, bestP.second);
            if (elapsed() > timeBudget * 0.18 && step + 1 < K) {
                for (int s2 = step + 1; s2 < K; s2++) {
                    long long bE = -1; pair<int, int> bP = {-1, -1};
                    for (auto& cp : candPairs) {
                        int a = cp.first, b = cp.second;
                        if (isTreeEdge[(size_t)a * N + b] || inAdded[(size_t)a * N + b]) continue;
                        long long g = 0;
                        for (auto& pr : sample) {
                            int x = pr.first, y = pr.second;
                            int cur = distFlat[(size_t)x * N + y];
                            int alt = min(distFlat[(size_t)x * N + a] + 1 + distFlat[(size_t)b * N + y],
                                          distFlat[(size_t)x * N + b] + 1 + distFlat[(size_t)a * N + y]);
                            if (alt < cur) g += cur - alt;
                        }
                        if (g > bE) { bE = g; bP = cp; }
                    }
                    if (bP.first < 0) break;
                    applyAdd(bP.first, bP.second);
                    added.push_back(bP);
                    linkEdge(bP.first, bP.second);
                }
                break;
            }
        }
    }
    while ((int)added.size() < K) { // pad (should not happen)
        int u = rng() % N, v = rng() % N;
        if (u != v && !inAdded[(size_t)min(u, v) * N + max(u, v)] && !isTreeEdge[(size_t)min(u, v) * N + max(u, v)]) {
            added.push_back({min(u, v), max(u, v)});
            linkEdge(u, v);
        }
    }
    long long curW = evalW();
    long long bestW = curW;
    vector<pair<int, int>> bestAdded = added;
    cerr << "start W = " << curW << " (W0 = " << W0 << ")\n";

    // ---------- phase 2: SA / hill climbing ----------
    long long sinceImprove = 0;
    long long evals = 0;
    while (elapsed() < timeBudget) {
        double frac = elapsed() / timeBudget;
        double T = 2500.0 * pow(0.02, frac); // 2500 -> 50
        int idx = rng() % added.size();
        auto old = added[idx];
        int nu, nv;
        int mode = rng() % 10;
        if (mode < 4) {
            nu = portals[rng() % portals.size()];
            nv = portals[rng() % portals.size()];
        } else if (mode < 7) { // relocate one endpoint
            if (rng() % 2) { nu = old.first; nv = portals[rng() % portals.size()]; }
            else { nu = portals[rng() % portals.size()]; nv = old.second; }
        } else if (mode < 9) { // slide one endpoint along a tree edge
            int endp = rng() % 2 ? old.first : old.second;
            int other = endp == old.first ? old.second : old.first;
            int deg = tOff[endp + 1] - tOff[endp];
            int w = tNbr[tOff[endp] + rng() % deg];
            nu = other; nv = w;
        } else {
            nu = rng() % N; nv = rng() % N;
        }
        if (nu == nv) continue;
        if (nu > nv) swap(nu, nv);
        if (isTreeEdge[(size_t)nu * N + nv] || inAdded[(size_t)nu * N + nv]) continue;
        unlinkEdge(old.first, old.second);
        linkEdge(nu, nv);
        long long tw = evalW();
        evals++;
        long long delta = tw - curW;
        bool accept = delta <= 0 || (T > 1.0 && (rng() % 1000000) / 1000000.0 < exp(-(double)delta / T));
        if (accept) {
            added[idx] = {nu, nv};
            curW = tw;
            if (tw < bestW) {
                bestW = tw;
                bestAdded = added;
                sinceImprove = 0;
            } else {
                sinceImprove++;
            }
        } else {
            unlinkEdge(nu, nv);
            linkEdge(old.first, old.second);
            sinceImprove++;
        }
        if (sinceImprove > 30000) {
            // restart from best with a 6-edge perturbation
            for (auto& e : added) unlinkEdge(e.first, e.second);
            added = bestAdded;
            for (auto& e : added) linkEdge(e.first, e.second);
            for (int t = 0; t < 6; t++) {
                int id2 = rng() % added.size();
                auto oe = added[id2];
                int a, b, tries = 0;
                do {
                    a = portals[rng() % portals.size()];
                    b = portals[rng() % portals.size()];
                    if (a > b) swap(a, b);
                    tries++;
                } while (tries < 50 && (a == b || isTreeEdge[(size_t)a * N + b] || inAdded[(size_t)a * N + b]));
                if (a == b || isTreeEdge[(size_t)a * N + b] || inAdded[(size_t)a * N + b]) continue;
                unlinkEdge(oe.first, oe.second);
                linkEdge(a, b);
                added[id2] = {a, b};
            }
            curW = evalW();
            sinceImprove = 0;
        }
    }
    cerr << "evals = " << evals << "\n";
    for (auto& e : bestAdded) cout << e.first + 1 << ' ' << e.second + 1 << "\n";
    cerr << "W = " << bestW << " (W0 = " << W0 << ")\n";
    return 0;
}
