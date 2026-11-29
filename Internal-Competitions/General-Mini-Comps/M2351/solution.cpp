// M2351 Circle Yeet
//
// A pass A -> B is approved by the player at X iff |X - B| <= |X - A|.
// Writing B = A + h*d with d a unit vector, this is
//     (X - A).d >= h / 2,
// so if q(d) denotes the K-th largest projection X.d over all players
// (K = ceil(N/2)), the pass is executed iff h <= 2 * (q(d) - A.d):
// the K-th most favourable player is exactly the pivotal voter.
//
// Trampoline: if |A| >= |T| + 2.5, then for every player
// |X - T| <= |T| + 1 <= |A| - 1 <= |X - A|, so the single pass
// A -> T is approved by everyone. The whole problem is therefore to
// reach such an A. A full-length jump along d changes the squared
// radius by |B|^2 - |A|^2 = 4 * q(d) * (q(d) - A.d) (at the exact
// limit h = 2(q(d) - A.d)), so gaining radius means finding jumps
// with q(d) > 0 pointing back across the circle. Jump lengths below
// are the maximum minus a tiny ABSOLUTE slack (0.01): the gain
// parabola 2hu + h^2 has slope ~2|A| near its right end, so a
// relative safety factor would destroy the gain of long jumps,
// while an absolute slack still leaves the pivotal voter a strict
// approval margin.
//
// Three attempts, in order:
//  1. Greedy gain: repeatedly take the jump maximising the radius
//     gain (720-direction fan, locally refined). Works whenever a
//     profitable heading keeps existing - in particular for even N,
//     where some axis splits the players evenly and ping-ponging
//     across it gains steadily. A stagnation guard (no |A|^2 growth
//     within 400 jumps) breaks basins with bursts of deepest-margin
//     jumps.
//  2. Beam-search gain: for odd N, q(-d) = -q(d), so a jump and its
//     reverse nearly cancel; gaining needs an orbit - lunge inward
//     at a favourable angle, crawl tangentially, flip back with a
//     radius-losing "escape" jump, crawl, lunge again - which no
//     one-step greedy finds. A beam search over jump sequences,
//     keeping the largest-radius point per 6-degree polar bucket,
//     preserves exactly the angular diversity such orbits need.
//  3. Greedy walk toward T (fan endpoints minimising the distance
//     to T, deepest-margin escapes, tangential endgame: the last
//     pass into T is made along the tangent at T, which at least
//     one side always approves).
#include <bits/stdc++.h>
using namespace std;

using Pt = pair<double, double>;

vector<Pt> circle_yeet(int N, Pt S, Pt T, vector<Pt> L) {
    const int K = (N + 1) / 2;                 // approvals needed
    const double PI = acos(-1.0);
    const size_t BUDGET = 1499999;             // max intermediate points
    const double MINM = 0.002;                 // min usable margin q(d) - A.d

    auto dot = [](Pt a, Pt b) { return a.first * b.first + a.second * b.second; };
    auto norm = [&](Pt a) { return sqrt(dot(a, a)); };
    auto add = [](Pt a, Pt b) { return Pt(a.first + b.first, a.second + b.second); };
    auto sub = [](Pt a, Pt b) { return Pt(a.first - b.first, a.second - b.second); };
    auto mul = [](Pt a, double t) { return Pt(a.first * t, a.second * t); };
    // Jump length for margin m: full length minus a small absolute
    // slack, so the pivotal voter keeps a strict margin.
    auto jumpLen = [](double m) { return (m >= 0.01) ? 2 * m - 0.01 : m; };

    vector<double> proj(N);
    // K-th largest projection of the players onto the direction phi.
    auto qk = [&](double phi) {
        double c = cos(phi), s = sin(phi);
        for (int i = 0; i < N; i++) proj[i] = L[i].first * c + L[i].second * s;
        nth_element(proj.begin(), proj.begin() + (K - 1), proj.end(), greater<double>());
        return proj[K - 1];
    };
    // Exact approval check for one pass (solver-side).
    auto approved = [&](Pt A, Pt B) {
        int cnt = 0;
        for (auto &X : L) {
            double dA = hypot(X.first - A.first, X.second - A.second);
            double dB = hypot(X.first - B.first, X.second - B.second);
            if (dB <= dA + 1e-9) cnt++;
        }
        return cnt >= K;
    };

    if (S == T) return {};
    if (approved(S, T)) return {};

    // Fan of directions with precomputed q values (q depends only on
    // the direction, not on the current point).
    const int F = 720;
    vector<double> fanQ(F), fanC(F), fanS(F);
    for (int j = 0; j < F; j++) {
        double phi = 2 * PI * j / F;
        fanQ[j] = qk(phi);
        fanC[j] = cos(phi);
        fanS[j] = sin(phi);
    }
    const double Rtar = norm(T) + 2.5;
    const double Rtar2 = Rtar * Rtar;

    // ---------------- Attempt 1: greedy gain ----------------
    {
        Pt A = S;
        vector<Pt> path;
        struct Cand { double phi, q; };
        vector<Cand> cs;
        auto gather = [&]() {
            cs.clear();
            for (int j = 0; j < F; j++) cs.push_back({2 * PI * j / F, fanQ[j]});
            double base = atan2(A.second, A.first);
            double toT = atan2(T.second - A.second, T.first - A.first);
            double extra[5] = {base + PI, base, base + PI / 2, base - PI / 2, toT};
            for (double phi : extra) cs.push_back({phi, qk(phi)});
        };
        function<double()> gainJump = [&]() {
            gather();
            double bestGain = 0, bestPhi = 0, bestH = 0;
            auto consider = [&](double phi, double q) {
                Pt d(cos(phi), sin(phi));
                double u = dot(A, d);
                double m = q - u;
                if (m < MINM) return;
                double h = jumpLen(m);
                double gain = 2 * h * u + h * h;
                if (gain > bestGain) { bestGain = gain; bestPhi = phi; bestH = h; }
            };
            for (auto &c : cs) consider(c.phi, c.q);
            if (bestH > 0) {
                double bp = bestPhi;
                for (double off : {-0.4, -0.2, 0.2, 0.4}) {
                    double phi = bp + off * PI / 180.0;
                    consider(phi, qk(phi));
                }
            }
            if (bestH == 0) return -1.0;
            A = add(A, mul(Pt(cos(bestPhi), sin(bestPhi)), bestH));
            path.push_back(A);
            return bestGain;
        };
        function<bool()> escapeJump = [&]() {
            gather();
            double bestM = MINM, bestPhi = 0;
            for (auto &c : cs) {
                Pt d(cos(c.phi), sin(c.phi));
                double m = c.q - dot(A, d);
                if (m > bestM) { bestM = m; bestPhi = c.phi; }
            }
            if (bestM <= MINM) return false;
            A = add(A, mul(Pt(cos(bestPhi), sin(bestPhi)), jumpLen(bestM)));
            path.push_back(A);
            return true;
        };
        int escapes = 0, tiny = 0;
        double snapR2 = dot(A, A);
        int sinceSnap = 0;
        bool done = false;
        while (path.size() < 30000) {
            if (approved(A, T) || norm(A) >= Rtar) { done = true; break; }
            double g = gainJump();
            if (g > 0) {
                escapes = 0;
                tiny = (g < 1e-3) ? tiny + 1 : 0;
                if (tiny > 300) break;
            } else {
                if (++escapes > 50) break;
                if (!escapeJump()) break;
            }
            double r2 = dot(A, A);
            if (r2 > snapR2 + 1.0) { snapR2 = r2; sinceSnap = 0; }
            else if (++sinceSnap > 400) {
                for (int b = 0; b < 30 && path.size() < 30000; b++)
                    if (!escapeJump()) break;
                snapR2 = dot(A, A);
                sinceSnap = 0;
            }
        }
        if (done) return path;
    }

    // ---------------- Attempt 2: beam-search gain ----------------
    {
        const int B = 60;                      // polar buckets (6 degrees)
        struct Node { Pt p; int parent; };
        vector<Node> pool;
        pool.reserve(1 << 20);
        pool.push_back({S, -1});
        auto bucketOf = [&](Pt p) {
            double a = atan2(p.second, p.first);
            if (a < 0) a += 2 * PI;
            int b = (int)(a / (2 * PI) * B);
            return min(b, B - 1);
        };
        vector<int> curNode(B, -1), nxtNode(B, -1);
        vector<double> nxtR2(B, -1);
        curNode[bucketOf(S)] = 0;
        double bestR2 = dot(S, S);
        int lastImprove = 0;
        const int MAXD = 12000;
        for (int depth = 0; depth < MAXD; depth++) {
            // Check current states for a finish.
            for (int b = 0; b < B; b++) {
                int nd = curNode[b];
                if (nd < 0) continue;
                Pt A = pool[nd].p;
                double r2 = dot(A, A);
                if (r2 >= Rtar2 || (r2 >= (norm(T) - 2) * (norm(T) - 2) && approved(A, T))) {
                    vector<Pt> path;
                    for (int x = nd; pool[x].parent >= 0; x = pool[x].parent)
                        path.push_back(pool[x].p);
                    reverse(path.begin(), path.end());
                    return path;
                }
            }
            fill(nxtNode.begin(), nxtNode.end(), -1);
            fill(nxtR2.begin(), nxtR2.end(), -1);
            bool any = false;
            for (int b = 0; b < B; b++) {
                int nd = curNode[b];
                if (nd < 0) continue;
                Pt A = pool[nd].p;
                for (int j = 0; j < F; j += 2) {
                    double u = A.first * fanC[j] + A.second * fanS[j];
                    double m = fanQ[j] - u;
                    if (m < MINM) continue;
                    double h = jumpLen(m);
                    Pt Bp(A.first + h * fanC[j], A.second + h * fanS[j]);
                    double r2 = dot(Bp, Bp);
                    int bb = bucketOf(Bp);
                    if (r2 > nxtR2[bb]) {
                        nxtR2[bb] = r2;
                        nxtNode[bb] = (int)pool.size();
                        pool.push_back({Bp, nd});
                        any = true;
                    }
                }
            }
            if (!any) break;
            curNode = nxtNode;
            double mx = 0;
            for (int b = 0; b < B; b++) if (nxtNode[b] >= 0) mx = max(mx, nxtR2[b]);
            if (mx > bestR2 + 1.0) { bestR2 = mx; lastImprove = depth; }
            else if (depth - lastImprove > 2500) break;   // stagnated
        }
    }

    // ---------------- Attempt 3: greedy walk toward T ----------------
    {
        Pt A = S;
        vector<Pt> path;
        struct Cand { double phi, q; };
        vector<Cand> cs;
        auto gather = [&]() {
            cs.clear();
            for (int j = 0; j < F; j++) cs.push_back({2 * PI * j / F, fanQ[j]});
            double base = atan2(A.second, A.first);
            double toT = atan2(T.second - A.second, T.first - A.first);
            double extra[5] = {base + PI, base, base + PI / 2, base - PI / 2, toT};
            for (double phi : extra) cs.push_back({phi, qk(phi)});
        };
        function<bool()> escapeJump = [&]() {
            gather();
            double bestM = MINM, bestPhi = 0;
            for (auto &c : cs) {
                Pt d(cos(c.phi), sin(c.phi));
                double m = c.q - dot(A, d);
                if (m > bestM) { bestM = m; bestPhi = c.phi; }
            }
            if (bestM <= MINM) return false;
            A = add(A, mul(Pt(cos(bestPhi), sin(bestPhi)), jumpLen(bestM)));
            path.push_back(A);
            return true;
        };
        int escapes = 0, bursts = 0;
        double snapD = norm(sub(T, A));
        int sinceSnap2 = 0;
        while (path.size() < BUDGET) {
            if (approved(A, T)) return path;
            double distT = norm(sub(T, A));
            if (distT < 3.0 && norm(T) > 1e-9) {
                Pt th(-T.second / norm(T), T.first / norm(T));
                bool done = false;
                for (double sgn : {1.0, -1.0}) {
                    Pt W = add(T, mul(th, 0.7 * sgn));
                    if (approved(A, W) && approved(W, T)) {
                        if (norm(sub(W, A)) > 1e-12) path.push_back(W);
                        done = true;
                        break;
                    }
                }
                if (done) return path;
            }
            gather();
            double bestDist = distT - 1e-12, bestPhi = 0, bestH = 0;
            Pt toT = sub(T, A);
            for (auto &c : cs) {
                Pt d(cos(c.phi), sin(c.phi));
                double m = c.q - dot(A, d);
                if (m < MINM) continue;
                double hmax = jumpLen(m);
                double aim = dot(toT, d);
                double hs[2] = {hmax, (aim > 0 ? min(hmax, aim) : -1.0)};
                for (double h : hs) {
                    if (h <= 0) continue;
                    Pt Bp = add(A, mul(d, h));
                    double dd = norm(sub(T, Bp));
                    if (dd < bestDist) { bestDist = dd; bestPhi = c.phi; bestH = h; }
                }
            }
            if (bestH > 0) {
                A = add(A, mul(Pt(cos(bestPhi), sin(bestPhi)), bestH));
                path.push_back(A);
                escapes = 0;
                double dNow = norm(sub(T, A));
                if (dNow < snapD - 1e-4 * max(1.0, snapD)) { snapD = dNow; sinceSnap2 = 0; }
                else if (++sinceSnap2 > 400) {
                    for (int b = 0; b < 30 && path.size() < BUDGET; b++)
                        if (!escapeJump()) break;
                    snapD = norm(sub(T, A));
                    sinceSnap2 = 0;
                    if (++bursts > 20) break;
                }
                continue;
            }
            if (++escapes > 200) break;
            if (!escapeJump()) break;
        }
        return path;  // best effort (not reached on valid tests)
    }
}
