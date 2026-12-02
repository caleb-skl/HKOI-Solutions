// M26CA A Walk in the Park
// Shortest path from (0, A) to (N, B) avoiding the interior
// of a convex polygon: the optimum is a polygonal chain
// through polygon vertices (or the straight segment), so
// build the visibility graph on {S, T} + polygon vertices
// and run Dijkstra per query.  A segment is visible iff it
// does not cross any polygon edge properly (touching at
// endpoints / grazing vertices is allowed) and its midpoint
// is not strictly inside the polygon.  All printed samples
// reproduce exactly (test 1 day 1 is sqrt(40)+sqrt(8) =
// 9.152982445 via vertex (6,3)).
#include <bits/stdc++.h>
using namespace std;

struct Pt { double x, y; };
static Pt operator-(Pt a, Pt b) { return {a.x - b.x, a.y - b.y}; }
static double cross(Pt a, Pt b) { return a.x * b.y - a.y * b.x; }
static double dist(Pt a, Pt b) { return hypot(a.x - b.x, a.y - b.y); }
const double EPS = 1e-9;

static int sgn(double v) { return (v > EPS) - (v < -EPS); }

// proper (interior-interior) crossing of segments p1p2, p3p4
static bool properCross(Pt p1, Pt p2, Pt p3, Pt p4) {
    double d1 = cross(p2 - p1, p3 - p1), d2 = cross(p2 - p1, p4 - p1);
    double d3 = cross(p4 - p3, p1 - p3), d4 = cross(p4 - p3, p2 - p3);
    return sgn(d1) * sgn(d2) < 0 && sgn(d3) * sgn(d4) < 0;
}

static bool strictlyInside(Pt p, const vector<Pt>& poly) {
    // convex polygon, vertices CCW: strictly inside iff left of every edge
    int K = (int)poly.size();
    for (int i = 0; i < K; i++) {
        Pt a = poly[i], b = poly[(i + 1) % K];
        if (cross(b - a, p - a) <= EPS) return false;
    }
    return true;
}

static bool visible(Pt a, Pt b, const vector<Pt>& poly) {
    int K = (int)poly.size();
    for (int i = 0; i < K; i++) {
        Pt c = poly[i], d = poly[(i + 1) % K];
        if (properCross(a, b, c, d)) return false;
    }
    Pt mid{(a.x + b.x) / 2, (a.y + b.y) / 2};
    if (strictlyInside(mid, poly)) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, M;
    int K, Q;
    if (!(cin >> N >> M >> K >> Q)) return 0;
    vector<Pt> poly(K);
    for (int i = 0; i < K; i++) {
        long long xi, yi;
        cin >> xi >> yi;
        poly[i] = {(double)xi, (double)yi};
    }
    cout.setf(ios::fixed);
    cout << setprecision(9);
    vector<Pt> nodes;
    nodes.reserve(K + 2);
    vector<vector<pair<int, double>>> adj;
    vector<double> dd;
    while (Q--) {
        long long A, B;
        cin >> A >> B;
        Pt S{0.0, (double)A}, T{(double)N, (double)B};
        nodes.clear();
        nodes.push_back(S);
        nodes.push_back(T);
        for (auto& p : poly) nodes.push_back(p);
        int V = (int)nodes.size();
        adj.assign(V, {});
        for (int i = 0; i < V; i++) {
            for (int j = i + 1; j < V; j++) {
                bool edge = false;
                if (i >= 2 && j == i + 1) edge = true;            // polygon boundary chain
                else if (i == 2 && j == V - 1 && K > 2) edge = true;
                else edge = visible(nodes[i], nodes[j], poly);
                if (edge) {
                    double w = dist(nodes[i], nodes[j]);
                    adj[i].push_back({j, w});
                    adj[j].push_back({i, w});
                }
            }
        }
        dd.assign(V, 1e100);
        dd[0] = 0;
        using Node = pair<double, int>;
        priority_queue<Node, vector<Node>, greater<Node>> pq;
        pq.push({0, 0});
        while (!pq.empty()) {
            auto [du, u] = pq.top(); pq.pop();
            if (du > dd[u]) continue;
            if (u == 1) break;
            for (auto [v, w] : adj[u]) {
                if (dd[u] + w < dd[v]) { dd[v] = dd[u] + w; pq.push({dd[v], v}); }
            }
        }
        cout << dd[1] + 1e-12 << "\n"; // tiny lift guards rounding at the 9th decimal
    }
    return 0;
}
