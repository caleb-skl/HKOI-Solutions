// M2305 Cupid's Arrow
// Walls are open axis-aligned segments; hitting a wall
// endpoint is a pass-through, hitting an interior reflects.
// K = 0: C must be on line AE outside the segment; the
// answer is the supremum recession before the segment to
// the farther point would cross a wall interior (INF if a
// side has no blocker).  A wall crossing strictly between
// A and E kills the straight shot.
// K = 1: in addition, one-bounce paths must bounce BETWEEN
// the two points (a bounce before both would put the bounce
// point on line AE, whose reflection cannot contain both A
// and E since the line is slanted; a bounce after both is
// past the end of the flight).  For an ordered pair
// (P1, P2) and a wall w, reflect P2 across w's line to P2*;
// the bounce point is B = line(P1, P2*) cap w (must be in
// w's interior), the segments P1-B and B-P2 must be clear,
// and C recedes from P1 away from B up to the nearest wall
// crossing on that ray.
#include <bits/stdc++.h>
using namespace std;
const double EPS = 1e-9;
const double INF = 1e100;
struct Pt { double x, y; };
Pt operator+(Pt a, Pt b) { return {a.x + b.x, a.y + b.y}; }
Pt operator-(Pt a, Pt b) { return {a.x - b.x, a.y - b.y}; }
Pt operator*(Pt a, double k) { return {a.x * k, a.y * k}; }
double norm(Pt a) { return hypot(a.x, a.y); }
struct Wall { bool vert; double c, lo, hi; }; // x=c, y in (lo,hi) if vert; else y=c, x in (lo,hi)
vector<Wall> walls;

// does the open segment P-Q cross w's interior?
bool segCross(Pt P, Pt Q, const Wall& w) {
    if (w.vert) {
        double dx = Q.x - P.x;
        if (fabs(dx) < EPS) {
            if (fabs(P.x - w.c) > EPS) return false;
            double a = min(P.y, Q.y), b = max(P.y, Q.y);
            return min(b, w.hi) - max(a, w.lo) > EPS; // positive-length overlap
        }
        double t = (w.c - P.x) / dx;
        if (t <= EPS || t >= 1 - EPS) return false;
        double y = P.y + t * (Q.y - P.y);
        return y > w.lo + EPS && y < w.hi - EPS;
    } else {
        double dy = Q.y - P.y;
        if (fabs(dy) < EPS) {
            if (fabs(P.y - w.c) > EPS) return false;
            double a = min(P.x, Q.x), b = max(P.x, Q.x);
            return min(b, w.hi) - max(a, w.lo) > EPS;
        }
        double t = (w.c - P.y) / dy;
        if (t <= EPS || t >= 1 - EPS) return false;
        double x = P.x + t * (Q.x - P.x);
        return x > w.lo + EPS && x < w.hi - EPS;
    }
}
bool segBlocked(Pt P, Pt Q) {
    for (auto& w : walls) if (segCross(P, Q, w)) return true;
    return false;
}
// nearest interior crossing of the ray O + s*d (s > 0, d unit) with any wall; INF if none
double rayBlocker(Pt O, Pt d) {
    double best = INF;
    for (auto& w : walls) {
        if (w.vert) {
            if (fabs(d.x) < EPS) {
                if (fabs(O.x - w.c) > EPS) continue;
                double s = (d.y > 0) ? (w.lo - O.y) : (O.y - w.hi);
                if (s > EPS) best = min(best, s);
            } else {
                double s = (w.c - O.x) / d.x;
                if (s <= EPS) continue;
                double y = O.y + s * d.y;
                if (y > w.lo + EPS && y < w.hi - EPS) best = min(best, s);
            }
        } else {
            if (fabs(d.y) < EPS) {
                if (fabs(O.y - w.c) > EPS) continue;
                double s = (d.x > 0) ? (w.lo - O.x) : (O.x - w.hi);
                if (s > EPS) best = min(best, s);
            } else {
                double s = (w.c - O.y) / d.y;
                if (s <= EPS) continue;
                double x = O.x + s * d.x;
                if (x > w.lo + EPS && x < w.hi - EPS) best = min(best, s);
            }
        }
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int K;
    if (!(cin >> K)) return 0;
    Pt A, E;
    cin >> A.x >> A.y >> E.x >> E.y;
    int N;
    cin >> N;
    for (int i = 0; i < N; i++) {
        double x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        if (x1 == x2) walls.push_back({true, x1, min(y1, y2), max(y1, y2)});
        else walls.push_back({false, y1, min(x1, x2), max(x1, x2)});
    }
    Pt d = E - A;
    double len = norm(d);
    // crossings of line A + t d with wall interiors
    vector<double> cross;
    for (auto& w : walls) {
        if (w.vert) {
            double t = (w.c - A.x) / d.x;
            double y = A.y + t * d.y;
            if (y > w.lo + EPS && y < w.hi - EPS) cross.push_back(t);
        } else {
            double t = (w.c - A.y) / d.y;
            double x = A.x + t * d.x;
            if (x > w.lo + EPS && x < w.hi - EPS) cross.push_back(t);
        }
    }
    bool midBlocked = false;
    for (double t : cross) if (t > EPS && t < 1 - EPS) midBlocked = true;
    double best = -1;
    bool anyInf = false;
    if (!midBlocked) {
        // side A: C at t < 0, far point E (t = 1)
        double tStar = -INF;
        for (double t : cross) if (t < -EPS) tStar = max(tStar, t);
        if (tStar == -INF) anyInf = true;
        else best = max(best, (1 - tStar) * len);
        // side E: C at t > 1, far point A (t = 0)
        tStar = INF;
        for (double t : cross) if (t > 1 + EPS) tStar = min(tStar, t);
        if (tStar == INF) anyInf = true;
        else best = max(best, tStar * len);
    }
    if (K == 1) {
        Pt P[2] = {A, E};
        for (int o = 0; o < 2; o++) {
            Pt P1 = P[o], P2 = P[1 - o];
            for (auto& w : walls) {
                Pt P2s = P2;
                if (w.vert) P2s.x = 2 * w.c - P2.x;
                else P2s.y = 2 * w.c - P2.y;
                // B = line(P1, P2s) intersect w's line
                Pt dir = P2s - P1;
                double bc; // coordinate of B along the wall
                Pt B;
                if (w.vert) {
                    if (fabs(dir.x) < EPS) continue;
                    double t = (w.c - P1.x) / dir.x;
                    B = P1 + dir * t;
                    bc = B.y;
                } else {
                    if (fabs(dir.y) < EPS) continue;
                    double t = (w.c - P1.y) / dir.y;
                    B = P1 + dir * t;
                    bc = B.x;
                }
                if (bc <= w.lo + EPS || bc >= w.hi - EPS) continue; // B must be interior
                if (segBlocked(P1, B)) continue;
                if (segBlocked(B, P2)) continue;
                Pt away = P1 - B;
                double ab = norm(away);
                away = away * (1.0 / ab);
                double s = rayBlocker(P1, away);
                if (s >= INF / 2) { anyInf = true; continue; }
                best = max(best, ab + s + norm(B - P2));
            }
        }
    }
    if (anyInf) cout << "INF\n";
    else if (best < 0) cout << ":(\n";
    else cout << fixed << setprecision(9) << best << "\n";
    return 0;
}
