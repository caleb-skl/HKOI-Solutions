// PL21K - Kario Mart
// Shortest simple polygon inside P2 \ interior(P1) that
// encloses P1. The shortest lap is a cycle in the
// visibility graph of the polygons' vertices (segments
// contained in the closed market region). Fix a slit
// segment from a point of P1 to a point of P2 (a ray
// from an interior point of P1): a shortest lap crosses
// the slit exactly once (two crossings would allow a
// shortcut along the slit), through a single visibility
// edge e, and the rest of the lap is a path between the
// endpoints of e that never crosses the slit. So the
// answer is min over slit-crossing edges e = (a, b) of
// |e| + dist(a, b) in the graph with all slit-crossing
// edges removed.
#include <bits/stdc++.h>
using namespace std;

struct Pt {
	double x, y;
	Pt() {}
	Pt(double x_, double y_) : x(x_), y(y_) {}
	Pt operator+(const Pt& o) const { return {x + o.x, y + o.y}; }
	Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }
	Pt operator*(double s) const { return {x * s, y * s}; }
};
static double cross(const Pt& a, const Pt& b) { return a.x * b.y - a.y * b.x; }
static double dot(const Pt& a, const Pt& b) { return a.x * b.x + a.y * b.y; }
static double norm(const Pt& a) { return sqrt(dot(a, a)); }
const double EPS = 1e-9;

static int sgn(double v) { return v > EPS ? 1 : (v < -EPS ? -1 : 0); }

// proper crossing: interiors intersect
static bool properCross(const Pt& a, const Pt& b, const Pt& c, const Pt& d) {
	int s1 = sgn(cross(b - a, c - a)), s2 = sgn(cross(b - a, d - a));
	int s3 = sgn(cross(d - c, a - c)), s4 = sgn(cross(d - c, b - c));
	return s1 * s2 < 0 && s3 * s4 < 0;
}
static bool onSeg(const Pt& a, const Pt& b, const Pt& p) { // p collinear with ab
	return dot(p - a, p - b) <= EPS;
}
// point in polygon (boundary counts as inside)
static bool inPoly(const vector<Pt>& P, const Pt& p, bool strict) {
	int n = (int)P.size();
	for (int i = 0; i < n; i++) {
		Pt a = P[i], b = P[(i + 1) % n];
		if (sgn(cross(b - a, p - a)) == 0 && onSeg(a, b, p)) return !strict;
	}
	bool inside = false;
	for (int i = 0; i < n; i++) {
		Pt a = P[i], b = P[(i + 1) % n];
		if ((a.y > p.y) != (b.y > p.y)) {
			double xint = a.x + (p.y - a.y) * (b.x - a.x) / (b.y - a.y);
			if (xint > p.x) inside = !inside;
		}
	}
	return inside;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<Pt> P1(N), P2(M);
	for (int i = 0; i < N; i++) cin >> P1[i].x >> P1[i].y;
	for (int i = 0; i < M; i++) cin >> P2[i].x >> P2[i].y;
	auto inMarket = [&](const Pt& p) {
		return inPoly(P2, p, false) && !inPoly(P1, p, true);
	};
	// segment (a, b) contained in the closed market region
	auto segOk = [&](const Pt& a, const Pt& b) {
		// no proper crossing with any polygon edge
		auto checkPoly = [&](const vector<Pt>& P) {
			int n = (int)P.size();
			for (int i = 0; i < n; i++)
				if (properCross(a, b, P[i], P[(i + 1) % n])) return false;
			return true;
		};
		if (!checkPoly(P1) || !checkPoly(P2)) return false;
		// split at vertices lying on the segment; test each piece's midpoint
		vector<double> ts = {0.0, 1.0};
		for (auto* PP : {&P1, &P2}) {
			for (auto& v : *PP) {
				if (sgn(cross(b - a, v - a)) == 0 && onSeg(a, b, v)) {
					double t = norm(v - a) / norm(b - a);
					if (t > 1e-12 && t < 1 - 1e-12) ts.push_back(t);
				}
			}
		}
		sort(ts.begin(), ts.end());
		for (size_t i = 0; i + 1 < ts.size(); i++) {
			double tm = (ts[i] + ts[i + 1]) / 2;
			Pt mid = a + (b - a) * tm;
			if (!inMarket(mid)) return false;
		}
		return true;
	};
	// interior point of P1: centroid of an ear
	Pt O(0, 0);
	{
		double area = 0;
		for (int i = 0; i < N; i++) area += cross(P1[i], P1[(i + 1) % N]);
		int ori = area > 0 ? 1 : -1; // +1 CCW, -1 CW
		bool found = false;
		for (int i = 0; i < N && !found; i++) {
			Pt u = P1[(i - 1 + N) % N], v = P1[i], w = P1[(i + 1) % N];
			if (sgn(cross(v - u, w - v)) != ori) continue; // reflex
			bool ear = true;
			for (int j = 0; j < N; j++) {
				if (j == i || j == (i - 1 + N) % N || j == (i + 1) % N) continue;
				Pt p = P1[j];
				int s1 = sgn(cross(v - u, p - u)), s2 = sgn(cross(w - v, p - v)), s3 = sgn(cross(u - w, p - w));
				if (s1 == ori && s2 == ori && s3 == ori) { ear = false; break; }
			}
			if (ear) { O = Pt((u.x + v.x + w.x) / 3, (u.y + v.y + w.y) / 3); found = true; }
		}
	}
	// vertices and visibility graph
	vector<Pt> V;
	for (auto& p : P1) V.push_back(p);
	for (auto& p : P2) V.push_back(p);
	int NV = (int)V.size();
	struct Edge { int u, v; double w; };
	vector<Edge> edges;
	for (int i = 0; i < NV; i++) {
		for (int j = i + 1; j < NV; j++) {
			if (segOk(V[i], V[j])) edges.push_back({i, j, norm(V[j] - V[i])});
		}
	}
	// try slit directions until one is generic (no vertex on the slit,
	// at least one crossing edge)
	double answer = 1e100;
	for (double theta : {0.77, 1.13, 0.31, 1.71, 2.23, 2.69}) {
		Pt d(cos(theta), sin(theta));
		// first hit on P1, then on P2
		auto rayHit = [&](const vector<Pt>& P, double tmin) {
			double best = 1e100;
			int n = (int)P.size();
			for (int i = 0; i < n; i++) {
				Pt a = P[i], b = P[(i + 1) % n];
				double denom = cross(d, b - a);
				if (fabs(denom) < 1e-12) continue;
				// O + t d = a + s (b - a), by Cramer
				double t = cross(a - O, b - a) / denom;
				double s = cross(a - O, d) / denom;
				if (t > tmin && s >= -1e-9 && s <= 1 + 1e-9) best = min(best, t);
			}
			return best;
		};
		double t1 = rayHit(P1, 1e-9);
		double t2 = rayHit(P2, t1 + 1e-7);
		if (t1 >= 1e99 || t2 >= 1e99) continue;
		// Use the ray segment from O, extended past P2's boundary, as
		// the slit for crossing tests: the lap lies in the market, so
		// it can only meet the extension at the P2 hit point itself —
		// which correctly counts laps running along P2's boundary
		// through that point, and laps along P1's boundary through
		// the P1 hit point.
		Pt A = O, B = O + d * (t2 + 2.0);
		bool degen = false;
		for (auto& v : V) {
			if (sgn(cross(B - A, v - A)) == 0 && onSeg(A, B, v)) { degen = true; break; }
		}
		if (degen) continue;
		// crossing edges
		vector<int> crossIdx;
		vector<char> isCross(edges.size(), 0);
		for (int i = 0; i < (int)edges.size(); i++) {
			if (properCross(V[edges[i].u], V[edges[i].v], A, B)) {
				isCross[i] = 1;
				crossIdx.push_back(i);
			}
		}
		if (crossIdx.empty()) continue;
		// adjacency of the non-crossing graph
		vector<vector<pair<int, double>>> adj(NV);
		for (int i = 0; i < (int)edges.size(); i++) {
			if (isCross[i]) continue;
			adj[edges[i].u].push_back({edges[i].v, edges[i].w});
			adj[edges[i].v].push_back({edges[i].u, edges[i].w});
		}
		// group crossing edges by endpoint u; one Dijkstra each
		map<int, vector<int>> byU;
		for (int i : crossIdx) byU[edges[i].u].push_back(i);
		double best = 1e100;
		vector<double> dist(NV);
		vector<char> done(NV);
		for (auto& [src, eis] : byU) {
			fill(dist.begin(), dist.end(), 1e100);
			fill(done.begin(), done.end(), 0);
			priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> pq;
			dist[src] = 0;
			pq.push({0, src});
			while (!pq.empty()) {
				auto [du, u] = pq.top(); pq.pop();
				if (done[u]) continue;
				done[u] = 1;
				for (auto [to, w] : adj[u]) {
					if (!done[to] && dist[to] > du + w) {
						dist[to] = du + w;
						pq.push({dist[to], to});
					}
				}
			}
			for (int i : eis) best = min(best, edges[i].w + dist[edges[i].v]);
		}
		answer = best;
		break;
	}
	cout.setf(ios::fixed);
	cout << setprecision(10) << answer << "\n";
	return 0;
}
