#include <bits/stdc++.h>
using namespace std;
const double INF = 1e100;
int N, M;
long long Ttarget;
vector<double> xs, ys;
vector<vector<double>> euclid;
vector<vector<double>> P;

struct State {
    vector<pair<int,int>> edges;
    vector<vector<char>> inEdge;
    vector<vector<double>> d; // APSP
    double S = 0;
};

double satisfaction(const vector<vector<double>> &d) {
    double s = 0;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (d[i][j] < INF/2 && P[i][j] > 0) s += P[i][j] / d[i][j];
    return s;
}
vector<vector<double>> floyd(const vector<pair<int,int>> &edges) {
    vector<vector<double>> d(N, vector<double>(N, INF));
    for (int i = 0; i < N; i++) d[i][i] = 0;
    for (auto &e : edges) {
        double w = euclid[e.first][e.second];
        d[e.first][e.second] = d[e.second][e.first] = w;
    }
    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++) if (d[i][k] < INF/2)
            for (int j = 0; j < N; j++) if (d[k][j] < INF/2)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    return d;
}
// gain of adding edge (u,v) to distance matrix d (does not modify d)
double gainAdd(const vector<vector<double>> &d, int u, int v) {
    double w = euclid[u][v];
    if (w >= d[u][v]) return 0.0;
    double gain = 0;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (P[i][j] == 0) continue;
            double nd = d[i][j];
            double a = d[i][u] + w + d[v][j];
            double b = d[i][v] + w + d[u][j];
            nd = min(nd, min(a, b));
            if (nd < d[i][j]) {
                double oldTerm = (d[i][j] >= INF/2) ? 0.0 : P[i][j] / d[i][j];
                gain += P[i][j] / nd - oldTerm;
            }
        }
    }
    return gain;
}
void applyAdd(vector<vector<double>> &d, int u, int v) {
    double w = euclid[u][v];
    vector<vector<double>> nd = d;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            double a = d[i][u] + w + d[v][j];
            double b = d[i][v] + w + d[u][j];
            nd[i][j] = min(d[i][j], min(a, b));
        }
    d.swap(nd);
}

State greedy(mt19937 &rng, double jitter) {
    State st;
    st.inEdge.assign(N, vector<char>(N, 0));
    st.d.assign(N, vector<double>(N, INF));
    for (int i = 0; i < N; i++) st.d[i][i] = 0;
    vector<pair<int,int>> cand;
    for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) cand.push_back({i, j});
    for (int step = 0; step < M; step++) {
        double bestGain = 0; int bu = -1, bv = -1;
        for (auto &e : cand) {
            int u = e.first, v = e.second;
            if (st.inEdge[u][v]) continue;
            double gn = gainAdd(st.d, u, v);
            if (jitter > 0) gn *= (1.0 + jitter * uniform_real_distribution<double>(-1, 1)(rng));
            if (gn > bestGain) { bestGain = gn; bu = u; bv = v; }
        }
        if (bu < 0) break;
        applyAdd(st.d, bu, bv);
        st.inEdge[bu][bv] = st.inEdge[bv][bu] = 1;
        st.edges.push_back({bu, bv});
    }
    st.S = satisfaction(st.d);
    return st;
}

State improve(State st) {
    // swap local search: try replacing one chosen edge by one non-edge
    bool changed = true;
    int rounds = 0;
    while (changed && rounds < 60) {
        changed = false; rounds++;
        vector<tuple<double,int,int>> addCand;
        for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++)
            if (!st.inEdge[i][j]) addCand.push_back({gainAdd(st.d, i, j), i, j});
        sort(addCand.rbegin(), addCand.rend());
        vector<tuple<double,int>> remCand;
        for (int ei = 0; ei < (int)st.edges.size(); ei++) {
            auto keep = st.edges;
            keep.erase(keep.begin() + ei);
            auto dd = floyd(keep);
            remCand.push_back({st.S - satisfaction(dd), ei});
        }
        sort(remCand.begin(), remCand.end());
        double bestDelta = 1e-9; int bestEi = -1, bu = -1, bv = -1;
        int limA = min((int)addCand.size(), 25), limR = min((int)remCand.size(), 25);
        for (int ri = 0; ri < limR; ri++) {
            int ei = get<1>(remCand[ri]);
            auto keep = st.edges;
            auto removed = keep[ei];
            keep.erase(keep.begin() + ei);
            auto dd = floyd(keep);
            double baseS = satisfaction(dd);
            for (int ai = 0; ai < limA; ai++) {
                int u = get<1>(addCand[ai]), v = get<2>(addCand[ai]);
                if ((u == removed.first && v == removed.second)) continue;
                double delta = baseS + gainAdd(dd, u, v) - st.S;
                if (delta > bestDelta) { bestDelta = delta; bestEi = ei; bu = u; bv = v; }
            }
        }
        if (bestEi >= 0) {
            auto removed = st.edges[bestEi];
            st.inEdge[removed.first][removed.second] = st.inEdge[removed.second][removed.first] = 0;
            st.edges.erase(st.edges.begin() + bestEi);
            st.edges.push_back({bu, bv});
            st.inEdge[bu][bv] = st.inEdge[bv][bu] = 1;
            st.d = floyd(st.edges);
            st.S = satisfaction(st.d);
            changed = true;
        }
    }
    return st;
}

int main(int argc, char **argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // argv[1] = region input, argv[2] = output file, argv[3] = restarts (optional)
    freopen(argv[1], "r", stdin);
    long long Tv;
    if (!(cin >> N >> M >> Tv)) return 0;
    Ttarget = Tv;
    xs.resize(N); ys.resize(N);
    for (int i = 0; i < N; i++) cin >> xs[i] >> ys[i];
    P.assign(N, vector<double>(N, 0));
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) { long long v; cin >> v; P[i][j] = v; }
    euclid.assign(N, vector<double>(N, 0));
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++)
        euclid[i][j] = hypot(xs[i] - xs[j], ys[i] - ys[j]);
    int restarts = argc > 3 ? atoi(argv[3]) : 6;
    mt19937 rng(12345);
    State best = improve(greedy(rng, 0.0));
    cerr << "greedy+improve: S = " << fixed << setprecision(3) << best.S << " / T = " << Ttarget << "\n";
    for (int r = 0; r < restarts && best.S < 1.05 * Ttarget; r++) {
        State cur = improve(greedy(rng, 0.15));
        cerr << "restart " << r << ": S = " << cur.S << "\n";
        if (cur.S > best.S) best = cur;
    }
    best = improve(best);
    ofstream out(argv[2]);
    for (auto &e : best.edges) out << e.first + 1 << ' ' << e.second + 1 << "\n";
    out.close();
    cout << "N=" << N << " M=" << M << " edges=" << best.edges.size()
         << " S=" << fixed << setprecision(3) << best.S << " T=" << Ttarget
         << " ratio=" << best.S / (double)Ttarget << "\n";
    return 0;
}
