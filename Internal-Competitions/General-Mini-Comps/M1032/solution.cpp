// M1032 The Keep
// At most one of the n segments may fail to pass through the keep
// point P (Sample 1 shows all three segments passing through it,
// so "exactly one is obsolete" is read as "at most one").  Find
// the set of points lying on at least n - 1 of the segments:
// empty -> "impossible", exactly one point -> print it, more ->
// "uncertain".
//
// For n >= 3, P lies on at least two of the first three segments,
// hence in one of their three pairwise intersections, each of
// which is empty, a single point, or (collinear overlap) a whole
// segment O.  Point candidates are tested against all segments.
// For an overlap O, every other segment meets O in the empty set,
// one point, or a sub-segment; writing the failure count on O as
// C + A(p) + P - m(p) (C = segments disjoint from O, A(p) =
// collinear-overlap segments not covering p, P = segments meeting
// O in exactly one point, m(p) = how many of those meet it at p)
// shows the valid part of O is found by sweeping the interval
// endpoints: a whole open cell with failure count <= 1 means
// "uncertain", otherwise only isolated critical points can be
// valid.  All geometry is exact: candidate points are kept in
// homogeneous integer coordinates (cross products of the line
// coefficients) and compared through __int128 arithmetic.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;
using i64 = long long;

static i128 iabs128(i128 v) { return v < 0 ? -v : v; }
static i128 igcd(i128 a, i128 b) {
    a = iabs128(a); b = iabs128(b);
    while (b != 0) { i128 r = a % b; a = b; b = r; }
    return a;
}

struct Pt { i64 x, y; };
struct Seg { Pt a, b; };
static bool isPointSeg(const Seg& s) { return s.a.x == s.b.x && s.a.y == s.b.y; }
static i128 cross128(i128 ax, i128 ay, i128 bx, i128 by) { return ax * by - ay * bx; }

// Homogeneous point (X/W, Y/W), W > 0.
struct HPt { i128 X, Y, W; };

static HPt makeHPt(i64 x, i64 y) { return {(i128)x, (i128)y, (i128)1}; }

// Canonical form: reduced fractions for x and y separately.
struct Canon { i128 xn, xd, yn, yd; };
static Canon canonOf(const HPt& p) {
    Canon c;
    i128 g = igcd(p.X, p.W);
    c.xn = p.X / g; c.xd = p.W / g;
    g = igcd(p.Y, p.W);
    c.yn = p.Y / g; c.yd = p.W / g;
    return c;
}
static bool operator<(const Canon& a, const Canon& b) {
    if (a.xn != b.xn) return a.xn < b.xn;
    if (a.xd != b.xd) return a.xd < b.xd;
    if (a.yn != b.yn) return a.yn < b.yn;
    return a.yd < b.yd;
}
static bool operator==(const Canon& a, const Canon& b) {
    return a.xn == b.xn && a.xd == b.xd && a.yn == b.yn && a.yd == b.yd;
}

// Line through a segment: A x + B y + C = 0 (not for point segments).
static void lineOf(const Seg& s, i128& A, i128& B, i128& C) {
    A = (i128)s.a.y - s.b.y;
    B = (i128)s.b.x - s.a.x;
    C = (i128)s.a.x * s.b.y - (i128)s.b.x * s.a.y;
}

static bool onSeg(const HPt& p, const Seg& s) {
    if (isPointSeg(s)) return p.X == (i128)s.a.x * p.W && p.Y == (i128)s.a.y * p.W;
    i128 A, B, C;
    lineOf(s, A, B, C);
    if (A * p.X + B * p.Y + C * p.W != 0) return false;
    i64 dx = s.b.x - s.a.x, dy = s.b.y - s.a.y;
    if (iabs128(dx) >= iabs128(dy)) {
        i128 lo = (i128)min(s.a.x, s.b.x) * p.W, hi = (i128)max(s.a.x, s.b.x) * p.W;
        return lo <= p.X && p.X <= hi;
    } else {
        i128 lo = (i128)min(s.a.y, s.b.y) * p.W, hi = (i128)max(s.a.y, s.b.y) * p.W;
        return lo <= p.Y && p.Y <= hi;
    }
}

static vector<Seg> segs;
static int countFail(const HPt& p) {
    int f = 0;
    for (const auto& s : segs) if (!onSeg(p, s)) f++;
    return f;
}

// Intersection of the two (non-degenerate, non-parallel) lines.
static HPt lineCross(const Seg& s1, const Seg& s2) {
    i128 A1, B1, C1, A2, B2, C2;
    lineOf(s1, A1, B1, C1);
    lineOf(s2, A2, B2, C2);
    HPt p;
    p.X = B1 * C2 - B2 * C1;
    p.Y = C1 * A2 - C2 * A1;
    p.W = A1 * B2 - A2 * B1;
    if (p.W < 0) { p.X = -p.X; p.Y = -p.Y; p.W = -p.W; }
    return p;
}

enum class IKind { EMPTY, POINT, OVERLAP };
struct IRes {
    IKind kind;
    HPt p;      // POINT
    Pt oa, ob;  // OVERLAP endpoints (integer points, oa != ob)
};

static IRes pairIntersect(const Seg& s1, const Seg& s2) {
    IRes r;
    r.kind = IKind::EMPTY;
    if (isPointSeg(s1) || isPointSeg(s2)) {
        const Seg& ps = isPointSeg(s1) ? s1 : s2;
        const Seg& os = isPointSeg(s1) ? s2 : s1;
        HPt p = makeHPt(ps.a.x, ps.a.y);
        if (onSeg(p, os)) { r.kind = IKind::POINT; r.p = p; }
        return r;
    }
    i128 d = cross128((i128)s1.b.x - s1.a.x, (i128)s1.b.y - s1.a.y,
                      (i128)s2.b.x - s2.a.x, (i128)s2.b.y - s2.a.y);
    if (d != 0) {
        HPt p = lineCross(s1, s2);
        if (onSeg(p, s1) && onSeg(p, s2)) { r.kind = IKind::POINT; r.p = p; }
        return r;
    }
    // Parallel: collinear?
    if (cross128((i128)s2.a.x - s1.a.x, (i128)s2.a.y - s1.a.y,
                 (i128)s1.b.x - s1.a.x, (i128)s1.b.y - s1.a.y) != 0) return r;
    // Collinear: project onto the dominant axis of s1.
    bool useX = iabs128((i128)s1.b.x - s1.a.x) >= iabs128((i128)s1.b.y - s1.a.y);
    auto axis = [&](const Pt& p) { return useX ? p.x : p.y; };
    i64 lo = max(min(axis(s1.a), axis(s1.b)), min(axis(s2.a), axis(s2.b)));
    i64 hi = min(max(axis(s1.a), axis(s1.b)), max(axis(s2.a), axis(s2.b)));
    if (lo > hi) return r;
    // Overlap endpoints are among the four endpoints lying on both segments.
    vector<Pt> cand;
    for (const Pt& e : {s1.a, s1.b, s2.a, s2.b}) {
        HPt hp = makeHPt(e.x, e.y);
        if (onSeg(hp, s1) && onSeg(hp, s2)) cand.push_back(e);
    }
    if (lo == hi) {
        r.kind = IKind::POINT;
        r.p = makeHPt(cand[0].x, cand[0].y);
        return r;
    }
    Pt mn = cand[0], mx = cand[0];
    for (const Pt& e : cand) {
        if (axis(e) < axis(mn)) mn = e;
        if (axis(e) > axis(mx)) mx = e;
    }
    r.kind = IKind::OVERLAP;
    r.oa = mn; r.ob = mx;
    return r;
}

// ---- Overlap analysis -------------------------------------------------
// A fraction for positions along the overlap segment's dominant axis.
struct Frac { i128 num, den; }; // den > 0
static int cmpFrac(const Frac& a, const Frac& b) {
    i128 l = a.num * b.den, r = b.num * a.den;
    if (l < r) return -1;
    if (l > r) return 1;
    return 0;
}
static bool operator<(const Frac& a, const Frac& b) { return cmpFrac(a, b) < 0; }
static bool operator==(const Frac& a, const Frac& b) { return cmpFrac(a, b) == 0; }

struct OverlapOutcome {
    bool hasValidCell = false;      // a whole interval of valid points
    vector<HPt> validPoints;        // isolated valid points on O
};

static OverlapOutcome analyseOverlap(const Pt& Oa, const Pt& Ob) {
    OverlapOutcome out;
    Seg O{Oa, Ob};
    bool useX = iabs128((i128)Ob.x - Oa.x) >= iabs128((i128)Ob.y - Oa.y);
    auto axisHPt = [&](const HPt& p) -> Frac {
        i128 num = useX ? p.X : p.Y;
        i128 g = igcd(num, p.W);
        return {num / g, p.W / g};
    };
    auto axisPt = [&](const Pt& p) -> Frac { return {(i128)(useX ? p.x : p.y), (i128)1}; };

    i64 C = 0;                       // segments disjoint from O
    vector<pair<i64, i64>> aSegs;    // collinear overlaps: axis intervals [lo, hi], lo < hi
    map<Frac, pair<int, HPt>> touch; // position -> (multiplicity, a point there)
    i64 P = 0;                       // segments meeting O in exactly one point

    Frac oLo = axisPt(Oa), oHi = axisPt(Ob);
    if (cmpFrac(oHi, oLo) < 0) swap(oLo, oHi);

    for (const auto& s : segs) {
        if (isPointSeg(s)) {
            HPt p = makeHPt(s.a.x, s.a.y);
            if (onSeg(p, O)) {
                Frac f = axisHPt(p);
                auto& e = touch[f];
                if (e.first == 0) e.second = p;
                e.first++;
                P++;
            } else C++;
            continue;
        }
        i128 dcross = cross128((i128)s.b.x - s.a.x, (i128)s.b.y - s.a.y,
                               (i128)Ob.x - Oa.x, (i128)Ob.y - Oa.y);
        bool parallel = (dcross == 0);
        bool collinear = parallel && cross128((i128)s.a.x - Oa.x, (i128)s.a.y - Oa.y,
                                              (i128)Ob.x - Oa.x, (i128)Ob.y - Oa.y) == 0;
        if (collinear) {
            i64 slo = min(useX ? s.a.x : s.a.y, useX ? s.b.x : s.b.y);
            i64 shi = max(useX ? s.a.x : s.a.y, useX ? s.b.x : s.b.y);
            i64 lo = max<i64>(slo, useX ? min(Oa.x, Ob.x) : min(Oa.y, Ob.y));
            i64 hi = min<i64>(shi, useX ? max(Oa.x, Ob.x) : max(Oa.y, Ob.y));
            if (lo > hi) { C++; continue; }
            if (lo == hi) {
                // the single common point: an endpoint of s or of O with this axis value
                Pt q = Oa;
                bool found = false;
                for (const Pt& e : {s.a, s.b, Oa, Ob}) {
                    if ((useX ? e.x : e.y) == lo && onSeg(makeHPt(e.x, e.y), O) && onSeg(makeHPt(e.x, e.y), s)) {
                        q = e; found = true; break;
                    }
                }
                (void)found;
                HPt p = makeHPt(q.x, q.y);
                Frac f = axisHPt(p);
                auto& e2 = touch[f];
                if (e2.first == 0) e2.second = p;
                e2.first++;
                P++;
            } else {
                aSegs.push_back({lo, hi});
            }
            continue;
        }
        if (parallel) { C++; continue; }
        HPt q = lineCross(s, O);
        if (onSeg(q, s) && onSeg(q, O)) {
            Frac f = axisHPt(q);
            auto& e = touch[f];
            if (e.first == 0) e.second = q;
            e.first++;
            P++;
        } else C++;
    }

    i64 totalA = (i64)aSegs.size();
    // Critical positions: O endpoints, A-interval endpoints, touch positions.
    map<Frac, HPt> critPoint; // position -> representative point (for integer positions)
    auto addCritPt = [&](const Pt& p) { critPoint[axisPt(p)] = makeHPt(p.x, p.y); };
    addCritPt(Oa); addCritPt(Ob);
    vector<i64> starts, ends;
    for (auto& iv : aSegs) {
        starts.push_back(iv.first);
        ends.push_back(iv.second);
        // interval endpoints are original endpoints lying on O; find representatives
        for (const auto& s : segs) {
            for (const Pt& e : {s.a, s.b}) {
                if ((useX ? e.x : e.y) == iv.first || (useX ? e.x : e.y) == iv.second) {
                    HPt hp = makeHPt(e.x, e.y);
                    if (onSeg(hp, O)) critPoint[axisPt(e)] = hp;
                }
            }
        }
    }
    sort(starts.begin(), starts.end());
    sort(ends.begin(), ends.end());
    auto coverCount = [&](const Frac& t) -> i64 {
        // #{intervals with lo <= t <= hi}
        i64 le = 0, lt = 0;
        for (i64 v : starts) { Frac fv{(i128)v, (i128)1}; if (cmpFrac(fv, t) <= 0) le++; }
        for (i64 v : ends) { Frac fv{(i128)v, (i128)1}; if (cmpFrac(fv, t) < 0) lt++; }
        return le - lt;
    };

    // All critical positions in order.
    vector<Frac> crit;
    crit.push_back(oLo); crit.push_back(oHi);
    for (auto& iv : aSegs) { crit.push_back({(i128)iv.first, (i128)1}); crit.push_back({(i128)iv.second, (i128)1}); }
    for (auto& kv : touch) crit.push_back(kv.first);
    sort(crit.begin(), crit.end());
    crit.erase(unique(crit.begin(), crit.end()), crit.end());

    // Sweep open cells between consecutive critical positions.
    for (size_t i = 0; i + 1 < crit.size(); i++) {
        // coverage strictly inside (crit[i], crit[i+1]): intervals with lo <= crit[i] and hi >= crit[i+1]
        i64 cov = 0;
        for (auto& iv : aSegs) {
            Frac lo{(i128)iv.first, (i128)1}, hi{(i128)iv.second, (i128)1};
            if (cmpFrac(lo, crit[i]) <= 0 && cmpFrac(hi, crit[i + 1]) >= 0) cov++;
        }
        i64 A = totalA - cov;
        if (C + A + P <= 1) out.hasValidCell = true;
    }
    // Evaluate critical points themselves.
    for (const Frac& t : crit) {
        i64 A = totalA - coverCount(t);
        i64 m = 0;
        auto it = touch.find(t);
        if (it != touch.end()) m = it->second.first;
        if (C + A + P - m <= 1) {
            if (it != touch.end()) out.validPoints.push_back(it->second.second);
            else {
                auto itp = critPoint.find(t);
                if (itp != critPoint.end()) out.validPoints.push_back(itp->second);
            }
        }
    }
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    segs.resize(n);
    for (int i = 0; i < n; i++) {
        cin >> segs[i].a.x >> segs[i].a.y >> segs[i].b.x >> segs[i].b.y;
    }
    if (n == 1) {
        cout << "uncertain\n";
        return 0;
    }
    if (n == 2) {
        // Valid set = points of s0 union s1.
        bool p0 = isPointSeg(segs[0]), p1 = isPointSeg(segs[1]);
        if (p0 && p1) {
            if (segs[0].a.x == segs[1].a.x && segs[0].a.y == segs[1].a.y) {
                cout << segs[0].a.x << ".00 " << segs[0].a.y << ".00\n";
            } else {
                cout << "uncertain\n";
            }
        } else {
            cout << "uncertain\n";
        }
        return 0;
    }
    set<Canon> candidates;
    bool uncertain = false;
    const int idx[3][2] = {{0, 1}, {0, 2}, {1, 2}};
    for (auto& pr : idx) {
        IRes r = pairIntersect(segs[pr[0]], segs[pr[1]]);
        if (r.kind == IKind::POINT) {
            if (countFail(r.p) <= 1) candidates.insert(canonOf(r.p));
        } else if (r.kind == IKind::OVERLAP) {
            OverlapOutcome oc = analyseOverlap(r.oa, r.ob);
            if (oc.hasValidCell) uncertain = true;
            for (const HPt& p : oc.validPoints) candidates.insert(canonOf(p));
        }
    }
    if (uncertain || candidates.size() >= 2) {
        cout << "uncertain\n";
    } else if (candidates.size() == 1) {
        const Canon& c = *candidates.begin();
        long double x = (long double)c.xn / (long double)c.xd;
        long double y = (long double)c.yn / (long double)c.yd;
        cout.setf(ios::fixed);
        cout << setprecision(10) << (double)x << ' ' << (double)y << "\n";
    } else {
        cout << "impossible\n";
    }
    return 0;
}
