#include <bits/stdc++.h>
using namespace std;

// M2454 The Great Awakening (output-only). Given the robots'
// positions (read from stdin in the awakeX.in format), produce a
// wake-up plan (in the awakeX.out format): one robot starts
// awake; every other robot is woken by exactly one already-awake
// robot, which visits its assigned targets in the listed order,
// moving in straight lines at unit speed. The makespan is the
// last wake-up time; smaller is better.
//
// Archived heuristic: an event-driven greedy broadcast. Robots
// become free when they finish travelling to their current
// target; whenever a robot is free and some robot is still
// asleep, the free robot is sent to the nearest still-asleep
// robot (nearest-neighbour queries over a uniform grid). The
// initial robot is chosen as the best of a few candidates
// (closest to the centroid, farthest from the centroid, and the
// first point). On the sample this produces the optimal
// makespan 6.

struct Pt { double x, y; };
static double distPt(const Pt &a, const Pt &b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<Pt> p(N);
    double minx = 1e300, maxx = -1e300, miny = 1e300, maxy = -1e300;
    for (int i = 0; i < N; i++) {
        long long xi, yi; cin >> xi >> yi;
        p[i] = {(double)xi, (double)yi};
        minx = min(minx, p[i].x); maxx = max(maxx, p[i].x);
        miny = min(miny, p[i].y); maxy = max(maxy, p[i].y);
    }
    // uniform grid over the bounding box for nearest-asleep queries
    double span = max({maxx - minx, maxy - miny, 1.0});
    int G = max(16, (int)ceil(sqrt((double)N)) * 2);
    double cell = span / G + 1e-9;
    vector<vector<int>> grid(G * G);
    auto cellOf = [&](const Pt &a) {
        int gx = min(G - 1, max(0, (int)((a.x - minx) / cell)));
        int gy = min(G - 1, max(0, (int)((a.y - miny) / cell)));
        return pair<int,int>(gx, gy);
    };
    for (int i = 0; i < N; i++) { auto [gx, gy] = cellOf(p[i]); grid[gy * G + gx].push_back(i); }

    vector<char> asleep(N);
    vector<vector<int>> targets(N);
    // simulate one broadcast from `root`; returns makespan, fills targets
    auto simulate = [&](int root) {
        fill(asleep.begin(), asleep.end(), 1);
        for (auto &t : targets) t.clear();
        asleep[root] = 0;
        int remaining = N - 1;
        // events: (time, robot) robot becomes free at its position
        using Ev = pair<double,int>;
        priority_queue<Ev, vector<Ev>, greater<Ev>> pq;
        pq.push({0.0, root});
        vector<Pt> pos = p;
        double makespan = 0;
        vector<char> reserved(N, 0);
        auto nearestAsleep = [&](const Pt &from) {
            auto [gx, gy] = cellOf(from);
            int best = -1; double bd = 1e300;
            for (int r = 0; ; r++) {
                bool anyCell = false;
                for (int dx = -r; dx <= r; dx++) for (int dy = -r; dy <= r; dy++) {
                    if (max(abs(dx), abs(dy)) != r) continue;
                    int x = gx + dx, y = gy + dy;
                    if (x < 0 || y < 0 || x >= G || y >= G) continue;
                    anyCell = true;
                    for (int j : grid[y * G + x]) if (asleep[j] && !reserved[j]) {
                        double d = distPt(from, p[j]);
                        if (d < bd) { bd = d; best = j; }
                    }
                }
                // stop once the ring is farther than the best found
                if (best >= 0 && r * cell > bd) break;
                if (!anyCell && r > 0) break;
                if (r > 2 * G) break;
            }
            return best;
        };
        while (!pq.empty() && remaining > 0) {
            auto [t, u] = pq.top(); pq.pop();
            if (remaining == 0) break;
            int v = nearestAsleep(pos[u]);
            if (v < 0) { pq.push({t + 1.0, u}); continue; } // all remaining reserved; wait
            reserved[v] = 1;
            targets[u].push_back(v);
            double arr = t + distPt(pos[u], p[v]);
            makespan = max(makespan, arr);
            pos[u] = p[v];
            asleep[v] = 0;
            remaining--;
            pq.push({arr, u}); // u continues after waking v
            pq.push({arr, v}); // v starts moving at once
        }
        return makespan;
    };

    Pt cen{0, 0};
    for (auto &q : p) { cen.x += q.x; cen.y += q.y; }
    cen.x /= N; cen.y /= N;
    int nearCen = 0, farCen = 0;
    for (int i = 0; i < N; i++) {
        if (distPt(p[i], cen) < distPt(p[nearCen], cen)) nearCen = i;
        if (distPt(p[i], cen) > distPt(p[farCen], cen)) farCen = i;
    }
    vector<int> candRoots = {nearCen, farCen, 0};
    if (N <= 60) { candRoots.clear(); for (int i = 0; i < N; i++) candRoots.push_back(i); }
    sort(candRoots.begin(), candRoots.end());
    candRoots.erase(unique(candRoots.begin(), candRoots.end()), candRoots.end());
    double bestMake = 1e300;
    int bestRoot = candRoots[0];
    vector<vector<int>> bestTargets;
    for (int r : candRoots) {
        double mk = simulate(r);
        if (mk < bestMake) { bestMake = mk; bestRoot = r; bestTargets = targets; }
    }
    cout << bestRoot + 1 << "\n";
    for (int i = 0; i < N; i++) {
        cout << bestTargets[i].size();
        for (int c : bestTargets[i]) cout << ' ' << c + 1;
        cout << "\n";
    }
    cerr << "makespan = " << fixed << setprecision(4) << bestMake << "\n";
    return 0;
}
