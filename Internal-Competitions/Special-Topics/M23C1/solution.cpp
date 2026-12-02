// M23C1 Aerobatics solver: maximise the minimum interior angle of a
// Hamiltonian path over the given points.
// Start: polar-angle order around the centroid. Improvement: simulated
// annealing with swap / relocate / segment-reverse moves, objective =
// (min angle, sum of 8 smallest angles) lexicographic-ish via a scalar
// score = minAngle * 1000 + sumSmallest8. Angles maintained in a
// multiset for O(log N) updates.
#include <bits/stdc++.h>
using namespace std;

int N;
double Z0;
vector<double> X, Y;

static inline double angleAt(const vector<int>& p, int k) {
    // angle at position k (0-based, 1..N-2) between neighbours
    int a = p[k], b = p[k - 1], c = p[k + 1];
    double xb = X[b] - X[a], yb = Y[b] - Y[a];
    double xc = X[c] - X[a], yc = Y[c] - Y[a];
    double dot = xb * xc + yb * yc;
    double nb = sqrt(xb * xb + yb * yb), nc = sqrt(xc * xc + yc * yc);
    double cs = max(-1.0, min(1.0, dot / (nb * nc)));
    return acos(cs) * 180.0 / M_PI;
}

int main(int argc, char** argv) {
    if (argc < 4) { fprintf(stderr, "usage: solve <in> <out> <seconds> [seed]\n"); return 1; }
    FILE* f = fopen(argv[1], "r");
    if (!f) return 1;
    int z0i;
    if (fscanf(f, "%d %d", &N, &z0i) != 2) return 1;
    Z0 = z0i;
    X.resize(N); Y.resize(N);
    for (int i = 0; i < N; i++) { long long xi, yi; fscanf(f, "%lld %lld", &xi, &yi); X[i] = xi; Y[i] = yi; }
    fclose(f);
    double budget = atof(argv[3]);
    unsigned seed = argc > 4 ? (unsigned)atoi(argv[4]) : 12345;
    mt19937 rng(seed);
    auto t0 = chrono::steady_clock::now();
    auto elapsed = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };

    // initial order: polar angle around centroid
    double cx = 0, cy = 0;
    for (int i = 0; i < N; i++) { cx += X[i]; cy += Y[i]; }
    cx /= N; cy /= N;
    vector<int> p(N);
    iota(p.begin(), p.end(), 0);
    sort(p.begin(), p.end(), [&](int a, int b) { return atan2(Y[a] - cy, X[a] - cx) < atan2(Y[b] - cy, X[b] - cx); });

    vector<double> ang(N, 0); // angles at positions 1..N-2
    multiset<double> ms;
    auto rebuild = [&]() {
        ms.clear();
        for (int k = 1; k + 1 < N; k++) { ang[k] = angleAt(p, k); ms.insert(ang[k]); }
    };
    rebuild();
    auto scoreOf = [&]() {
        double s = 0; int cnt = 0;
        for (double v : ms) { s += v; if (++cnt == 8) break; }
        return (*ms.begin()) * 1000.0 + s;
    };
    double curScore = scoreOf();
    vector<int> bestP = p;
    double bestScore = curScore;

    vector<int> affected;
    affected.reserve(16);
    long long iter = 0;
    while (elapsed() < budget) {
        iter++;
        double frac = elapsed() / budget;
        double temp = 30.0 * pow(0.001, frac); // 30 -> 0.03 degrees-ish scale on score/1000
        int move = rng() % 3;
        vector<int> oldIdx; // positions whose angles may change
        int i = rng() % N, j = rng() % N;
        if (i == j) continue;
        if (move == 0) { // swap positions i, j
            swap(p[i], p[j]);
            for (int d = -1; d <= 1; d++) for (int q : {i + d, j + d}) if (q >= 1 && q + 1 < N) oldIdx.push_back(q);
        } else if (move == 1) { // relocate p[i] to position j
            int v = p[i];
            p.erase(p.begin() + i);
            p.insert(p.begin() + j, v);
            int lo = min(i, j), hi = max(i, j);
            for (int d = -1; d <= 1; d++) for (int q : {lo + d, hi + d}) if (q >= 1 && q + 1 < N) oldIdx.push_back(q);
        } else { // reverse segment [i, j]
            if (i > j) swap(i, j);
            reverse(p.begin() + i, p.begin() + j + 1);
            for (int d = -1; d <= 1; d++) for (int q : {i + d, j + d}) if (q >= 1 && q + 1 < N) oldIdx.push_back(q);
        }
        sort(oldIdx.begin(), oldIdx.end());
        oldIdx.erase(unique(oldIdx.begin(), oldIdx.end()), oldIdx.end());
        // tentatively update angles
        vector<double> oldAng;
        for (int q : oldIdx) { auto it = ms.find(ang[q]); ms.erase(it); oldAng.push_back(ang[q]); }
        for (int q : oldIdx) { ang[q] = angleAt(p, q); ms.insert(ang[q]); }
        double newScore = scoreOf();
        double delta = newScore - curScore;
        bool accept = delta >= 0 || rng() < (unsigned)(exp(delta / (temp * 1000.0 + 1e-9)) * UINT_MAX);
        // note: score scale ~ minAngle*1000; temp is in "degrees" -> convert
        if (accept) {
            curScore = newScore;
            if (newScore > bestScore) { bestScore = newScore; bestP = p; }
        } else {
            // undo: remove new angles, restore old permutation by re-applying inverse
            for (int q : oldIdx) { auto it = ms.find(ang[q]); ms.erase(it); }
            if (move == 0) swap(p[i], p[j]);
            else if (move == 1) { int v = p[j]; p.erase(p.begin() + j); p.insert(p.begin() + i, v); }
            else reverse(p.begin() + min(i, j), p.begin() + max(i, j) + 1);
            for (size_t t = 0; t < oldIdx.size(); t++) { ang[oldIdx[t]] = oldAng[t]; ms.insert(oldAng[t]); }
        }
        if (iter % 200000 == 0) { // restart from best occasionally
            if (p != bestP) { p = bestP; rebuild(); curScore = scoreOf(); }
        }
    }
    // final min angle of best
    p = bestP;
    double mn = 1e9;
    for (int k = 1; k + 1 < N; k++) mn = min(mn, angleAt(p, k));
    FILE* o = fopen(argv[2], "w");
    for (int v : p) fprintf(o, "%d\n", v + 1);
    fclose(o);
    fprintf(stderr, "%s: min angle = %.4f (Z0 = %.0f), iters = %lld\n", argv[2], mn, Z0, iter);
    return 0;
}
