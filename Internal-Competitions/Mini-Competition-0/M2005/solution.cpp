// M2005 Corona and Office
// Count lattice points within distance D of a polyline of
// at most 5 segments.  Row by row: each segment's capsule
// meets the row in one interval (capsules are convex);
// compute it with doubles from the two end-discs and the
// side strip, snap to integers, fix the boundary with an
// exact integer distance test, merge intervals over the
// segments and add the integer counts.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

struct Seg { long long ax, ay, bx, by; };
long long Dglob;
vector<Seg> segs;

// exact: is (x, y) within distance D of segment s?
bool inside(long long x, long long y, const Seg& s) {
    i128 dx = s.bx - s.ax, dy = s.by - s.ay;
    i128 px = x - s.ax, py = y - s.ay;
    i128 L2 = dx * dx + dy * dy;
    i128 D2 = (i128)Dglob * Dglob;
    if (L2 == 0) return px * px + py * py <= D2;
    i128 dot = px * dx + py * dy;
    if (dot <= 0) return px * px + py * py <= D2;
    if (dot >= L2) {
        i128 qx = x - s.bx, qy = y - s.by;
        return qx * qx + qy * qy <= D2;
    }
    i128 cross = dx * py - dy * px;
    return cross * cross <= D2 * L2;
}

// approximate interval of the capsule on row y; false if empty
bool rowInterval(long long y, const Seg& s, double& lo, double& hi) {
    double D = (double)Dglob;
    bool have = false;
    lo = 1e100; hi = -1e100;
    auto add = [&](double a, double b) {
        if (a > b) swap(a, b);
        lo = min(lo, a); hi = max(hi, b); have = true;
    };
    // end discs
    for (int e = 0; e < 2; e++) {
        double cx = e ? (double)s.bx : (double)s.ax;
        double cy = e ? (double)s.by : (double)s.ay;
        double dyv = (double)y - cy;
        if (fabs(dyv) <= D) {
            double w = sqrt(max(0.0, D * D - dyv * dyv));
            add(cx - w, cx + w);
        }
    }
    // side strip: projection parameter in [0,1] and |cross| <= D * len
    double dx = (double)(s.bx - s.ax), dy = (double)(s.by - s.ay);
    double L2 = dx * dx + dy * dy;
    if (L2 > 0) {
        double slo = -1e100, shi = 1e100;
        bool ok = true;
        // t in [0,1]: (x - ax) dx + (y - ay) dy in [0, L2]
        double c0 = -((double)y - s.ay) * dy; // (x-ax)*dx must be in [c0, c0 + L2]
        if (fabs(dx) > 0) {
            double a = s.ax + c0 / dx, b = s.ax + (c0 + L2) / dx;
            if (a > b) swap(a, b);
            slo = max(slo, a); shi = min(shi, b);
        } else {
            if (c0 > 0 || c0 + L2 < 0) ok = false;
        }
        // |dx (y - ay) - dy (x - ax)| <= D sqrt(L2)
        double cc = dx * ((double)y - s.ay);
        double lim = D * sqrt(L2);
        if (fabs(dy) > 0) {
            double a = s.ax + (cc - lim) / dy, b = s.ax + (cc + lim) / dy;
            if (a > b) swap(a, b);
            slo = max(slo, a); shi = min(shi, b);
        } else {
            if (fabs(cc) > lim) ok = false;
        }
        if (ok && slo <= shi) add(slo, shi);
    }
    return have;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long D;
    if (!(cin >> N >> D)) return 0;
    Dglob = D;
    long long xc, yc;
    cin >> xc >> yc;
    long long px = xc, py = yc;
    long long minY = yc, maxY = yc;
    for (int i = 0; i < N; i++) {
        long long x, y;
        cin >> x >> y;
        segs.push_back({px, py, x, y});
        px = x; py = y;
        minY = min(minY, y); maxY = max(maxY, y);
    }
    long long total = 0;
    vector<pair<long long, long long>> iv;
    for (long long y = minY - D; y <= maxY + D; y++) {
        iv.clear();
        for (auto& s : segs) {
            double lo, hi;
            if (!rowInterval(y, s, lo, hi)) continue;
            long long ilo = (long long)ceil(lo - 1e-7);
            long long ihi = (long long)floor(hi + 1e-7);
            while (ilo <= ihi && !inside(ilo, y, s)) ilo++;
            while (ihi >= ilo && !inside(ihi, y, s)) ihi--;
            while (inside(ilo - 1, y, s)) ilo--;
            while (inside(ihi + 1, y, s)) ihi++;
            if (ilo <= ihi) iv.push_back({ilo, ihi});
        }
        sort(iv.begin(), iv.end());
        long long curL = 0, curR = 0;
        bool open = false;
        for (auto& [l, r] : iv) {
            if (!open || l > curR + 1) {
                if (open) total += curR - curL + 1;
                curL = l; curR = r; open = true;
            } else curR = max(curR, r);
        }
        if (open) total += curR - curL + 1;
    }
    cout << total << "\n";
    return 0;
}
