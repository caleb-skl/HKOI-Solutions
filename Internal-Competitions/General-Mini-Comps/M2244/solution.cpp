// M2244 Dynamic Training (output-only task)
//
// Pair up N points in the plane (N even) so that the sum of the
// Euclidean distances of the pairs is as small as possible. The judge
// distributes the inputs as files and scores a submission by
// 10 * 10^((T/D)^0.85) % per case, where T is the submitted total cost
// and D is the best total cost found by the organisers -- so this is a
// heuristic solver: exact minimum-weight perfect matching is far too
// slow for the largest case (N = 100000).
//
// Method (deterministic):
//   * N <= 22: exact optimum by DP over subsets (2^N states) -- this
//     covers the judge's N = 6 case with a provably optimal answer.
//   * Larger N, near O(N log N) heuristic:
//     1. Initial pairing by recursive median split: split the point
//        set along its wider-spread coordinate at the median until
//        blocks are small (<= 32 points), then pair greedily by
//        nearest neighbour inside each block.
//     2. Local improvement alternating two moves until neither helps:
//        2-swaps -- for two pairs (a,b), (c,d) try the re-pairings
//        (a,c)+(b,d) and (a,d)+(b,c) whenever c or d is among the K
//        nearest neighbours of a (uniform grid index); and 3-pair
//        rewirings -- take three nearby pairs and substitute their
//        cheapest of the 15 matchings of the six points, which
//        escapes 2-swap local optima.
//     3. Iterated local search on top: random kicks (shuffle the
//        points of a few pairs and re-pair them) followed by
//        re-descent, keeping the best pairing seen. Pure local search
//        can sit ~15% above the optimum on small random instances;
//        the kicks cross those multi-pair barriers. A fixed-seed RNG
//        keeps the program deterministic.
//
// The program reads the judge input format from stdin (N, then N
// lines "x y") and prints the pairing as one line of 1-based indices:
// a_1 b_1 a_2 b_2 ... with each index used exactly once.
#include <bits/stdc++.h>
using namespace std;

struct Pt {
    long long x, y;
};

int N;
vector<Pt> P;
vector<int> mate_; // mate_[i] = index paired with i

inline double distPt(int i, int j) {
    double dx = double(P[i].x - P[j].x);
    double dy = double(P[i].y - P[j].y);
    return sqrt(dx * dx + dy * dy);
}

// ---------- initial pairing: recursive median split ----------
// Invariant: ids.size() is even, so every block can be paired exactly.
void initialPair(vector<int> ids) {
    if (ids.size() <= 32) {
        // Greedy nearest-neighbour pairing inside the block.
        vector<char> used(ids.size(), 0);
        for (size_t a = 0; a < ids.size(); ++a) {
            if (used[a]) continue;
            int best = -1;
            double bd = 1e300;
            for (size_t b = a + 1; b < ids.size(); ++b) {
                if (used[b]) continue;
                double d = distPt(ids[a], ids[b]);
                if (d < bd) { bd = d; best = (int)b; }
            }
            // An even number of unpaired points remains, so best >= 0.
            mate_[ids[a]] = ids[best];
            mate_[ids[best]] = ids[a];
            used[a] = used[best] = 1;
        }
        return;
    }
    long long mnx = LLONG_MAX, mxx = LLONG_MIN, mny = LLONG_MAX, mxy = LLONG_MIN;
    for (int id : ids) {
        mnx = min(mnx, P[id].x); mxx = max(mxx, P[id].x);
        mny = min(mny, P[id].y); mxy = max(mxy, P[id].y);
    }
    bool splitX = (mxx - mnx) >= (mxy - mny);
    size_t half = ids.size() / 2;
    if (half % 2 == 1) --half; // keep both halves even
    nth_element(ids.begin(), ids.begin() + half, ids.end(),
                [&](int a, int b) { return splitX ? P[a].x < P[b].x : P[a].y < P[b].y; });
    vector<int> lo(ids.begin(), ids.begin() + half), hi(ids.begin() + half, ids.end());
    initialPair(std::move(lo));
    initialPair(std::move(hi));
}

// ---------- neighbour search: uniform grid ----------
struct Grid {
    double cell;             // cell size in coordinate units (>= 1)
    long long ox, oy;        // origin (min x, min y)
    int gw;                  // grid width in cells
    unordered_map<long long, vector<int>> buckets;
    long long key(int cx, int cy) const { return (long long)cx + (long long)cy * gw; }
    pair<int, int> cellOf(int i) const {
        int cx = int((P[i].x - ox) / cell);
        int cy = int((P[i].y - oy) / cell);
        return {cx, cy};
    }
    void build() {
        long long mnx = LLONG_MAX, mxx = LLONG_MIN, mny = LLONG_MAX, mxy = LLONG_MIN;
        for (auto& p : P) {
            mnx = min(mnx, p.x); mxx = max(mxx, p.x);
            mny = min(mny, p.y); mxy = max(mxy, p.y);
        }
        ox = mnx; oy = mny;
        double area = max(1.0, double(mxx - mnx + 1)) * max(1.0, double(mxy - mny + 1));
        cell = max(1.0, sqrt(area / max(1, N))); // ~1 point per cell on average
        gw = int((mxx - mnx) / cell) + 2;
        buckets.reserve(N * 2);
        for (int i = 0; i < N; ++i) {
            auto c = cellOf(i);
            buckets[key(c.first, c.second)].push_back(i);
        }
    }
    // Collect up to K nearest other points to i (approximate: expanding
    // rings of cells until enough candidates are gathered).
    void neighbours(int i, int K, vector<int>& out) const {
        out.clear();
        auto c = cellOf(i);
        vector<pair<double, int>> cand;
        for (int ring = 0; (int)cand.size() < K && ring <= 8; ++ring) {
            for (int dx = -ring; dx <= ring; ++dx) {
                for (int dy = -ring; dy <= ring; ++dy) {
                    if (max(abs(dx), abs(dy)) != ring) continue;
                    int cx = c.first + dx, cy = c.second + dy;
                    if (cx < 0 || cy < 0 || cx >= gw) continue;
                    auto it = buckets.find(key(cx, cy));
                    if (it == buckets.end()) continue;
                    for (int j : it->second) {
                        if (j == i) continue;
                        double dxp = double(P[i].x - P[j].x);
                        double dyp = double(P[i].y - P[j].y);
                        cand.emplace_back(dxp * dxp + dyp * dyp, j);
                        // Degenerate inputs (e.g. all points equal) can
                        // put ~N points in one cell; K nearest are all
                        // we need, so stop gathering early.
                        if ((int)cand.size() >= 4 * K) break;
                    }
                }
            }
        }
        nth_element(cand.begin(), cand.begin() + min(K, (int)cand.size()), cand.end());
        sort(cand.begin(), cand.begin() + min(K, (int)cand.size()));
        int take = min(K, (int)cand.size());
        for (int t = 0; t < take; ++t) out.push_back(cand[t].second);
        sort(out.begin(), out.end()); // deterministic order
        out.erase(unique(out.begin(), out.end()), out.end());
    }
};

// ---------- exact solver for small N (subset DP) ----------
// dp[mask] = minimum cost of pairing exactly the points of mask.
// Used for N <= 22, where 2^N states are cheap; this covers the
// judge's N = 6 case with a provably optimal answer.
vector<double> dpExact;
vector<int> choiceExact;

double exactRec(int mask) {
    if (mask == 0) return 0.0;
    double& res = dpExact[mask];
    if (res >= 0) return res;
    int i = __builtin_ctz(mask);
    int rest = mask ^ (1 << i);
    res = 1e300;
    for (int j = i + 1; j < N; ++j) {
        if (!(rest & (1 << j))) continue;
        double c = distPt(i, j) + exactRec(rest ^ (1 << j));
        if (c < res) { res = c; choiceExact[mask] = j; }
    }
    return res;
}

void exactSolve() {
    int SZ = 1 << N;
    dpExact.assign(SZ, -1.0);
    choiceExact.assign(SZ, -1);
    int mask = SZ - 1;
    exactRec(mask);
    while (mask) {
        int i = __builtin_ctz(mask);
        int j = choiceExact[mask];
        mate_[i] = j;
        mate_[j] = i;
        mask ^= (1 << i) ^ (1 << j);
    }
}

// ---------- local improvement: 2-swap and 3-pair rewiring ----------
double totalCost() {
    double s = 0;
    for (int i = 0; i < N; ++i) if (i < mate_[i]) s += distPt(i, mate_[i]);
    return s;
}

// Neighbour lists are static (points never move), so they are built
// once and shared by all improvement passes.
vector<vector<int>> NBRS;

// One pass of 2-swaps; returns true if anything improved.
bool pass2() {
    bool any = false;
    for (int a = 0; a < N; ++a) {
        int b = mate_[a];
        const vector<int>& cand = NBRS[a];
        double dab = distPt(a, b);
        int bestC = -1;
        double bestGain = 1e-9;
        bool bestFlip = false;
        for (int c : cand) {
            int d = mate_[c];
            if (d == a || c == b || d == b) continue;
            double dcd = distPt(c, d);
            // re-pairing 1: (a,c) + (b,d)
            double g1 = dab + dcd - distPt(a, c) - distPt(b, d);
            if (g1 > bestGain) { bestGain = g1; bestC = c; bestFlip = false; }
            // re-pairing 2: (a,d) + (b,c)
            double g2 = dab + dcd - distPt(a, d) - distPt(b, c);
            if (g2 > bestGain) { bestGain = g2; bestC = c; bestFlip = true; }
        }
        if (bestC >= 0) {
            int c = bestC, d = mate_[c];
            if (!bestFlip) { // (a,c) + (b,d)
                mate_[a] = c; mate_[c] = a;
                mate_[b] = d; mate_[d] = b;
            } else {         // (a,d) + (b,c)
                mate_[a] = d; mate_[d] = a;
                mate_[b] = c; mate_[c] = b;
            }
            any = true;
        }
    }
    return any;
}

// The 15 perfect matchings of positions {0..5}, each as a partner
// array (pat[t] = partner position of t). Generated once.
const vector<array<int, 6>>& matchings6() {
    static const vector<array<int, 6>> pats = [] {
        vector<array<int, 6>> out;
        array<int, 6> cur;
        cur.fill(-1);
        function<void()> rec = [&] {
            int a = -1;
            for (int t = 0; t < 6; ++t) if (cur[t] == -1) { a = t; break; }
            if (a == -1) { out.push_back(cur); return; }
            for (int b = a + 1; b < 6; ++b) {
                if (cur[b] != -1) continue;
                cur[a] = b; cur[b] = a;
                rec();
                cur[a] = cur[b] = -1;
            }
        };
        rec();
        return out;
    }();
    return pats;
}

// One pass of 3-pair rewirings: for each point a, take the pairs of
// a's nearest neighbours and try every re-matching of the six points
// of three pairs. Escapes 2-swap local optima. Returns true on any
// improvement.
bool pass3() {
    const int L = 5; // candidate pairs kept per point
    bool any = false;
    vector<int> pairReps;
    const auto& pats = matchings6();
    for (int a = 0; a < N; ++a) {
        int b = mate_[a];
        pairReps.clear();
        for (int c : NBRS[a]) {
            int rep = min(c, mate_[c]);
            if (rep == min(a, b)) continue;
            if (find(pairReps.begin(), pairReps.end(), rep) == pairReps.end())
                pairReps.push_back(rep);
            if ((int)pairReps.size() >= L) break;
        }
        double bestGain = 1e-9;
        array<int, 6> bestV{};
        array<int, 6> bestPairs{};
        for (size_t x = 0; x < pairReps.size(); ++x) {
            for (size_t y = x + 1; y < pairReps.size(); ++y) {
                int c = pairReps[x], d = mate_[c];
                int e = pairReps[y], f = mate_[e];
                array<int, 6> v = {a, b, c, d, e, f};
                double dm[6][6];
                for (int s = 0; s < 6; ++s)
                    for (int t = s + 1; t < 6; ++t)
                        dm[s][t] = dm[t][s] = distPt(v[s], v[t]);
                double cur = dm[0][1] + dm[2][3] + dm[4][5];
                for (const auto& pat : pats) {
                    double mc = 0;
                    for (int t = 0; t < 6; ++t) if (t < pat[t]) mc += dm[t][pat[t]];
                    if (cur - mc > bestGain) {
                        bestGain = cur - mc;
                        bestV = v;
                        for (int t = 0; t < 6; ++t) bestPairs[t] = v[pat[t]];
                    }
                }
            }
        }
        if (bestGain > 1e-9) {
            for (int t = 0; t < 6; ++t) mate_[bestV[t]] = bestPairs[t];
            any = true;
        }
    }
    return any;
}

void buildNeighbours(const Grid& g) {
    const int K = 16;
    NBRS.assign(N, {});
    vector<int> cand;
    for (int i = 0; i < N; ++i) {
        g.neighbours(i, K, cand);
        NBRS[i] = cand;
    }
}

// Descend to a local optimum under 2-swaps and 3-pair rewirings.
void descend() {
    for (int round = 0; round < 12; ++round) {
        while (pass2()) {}
        if (!pass3()) break;
    }
}

// Deterministic RNG (splitmix64, fixed seed) for the perturbation
// kicks below -- the whole program stays deterministic.
struct SplitMix {
    unsigned long long s;
    explicit SplitMix(unsigned long long seed) : s(seed) {}
    unsigned long long next() {
        unsigned long long z = (s += 0x9E3779B97F4A7C15ULL);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        return z ^ (z >> 31);
    }
    int below(int n) { return int(next() % (unsigned long long)n); }
};

// Random kick: pick k pairs, shuffle their 2k points, re-pair
// consecutively. Breaks coordinated multi-pair barriers that pure
// 2-swap / 3-pair local search cannot cross.
void kick(int k, SplitMix& rng) {
    vector<int> leaders;
    leaders.reserve(N / 2);
    for (int i = 0; i < N; ++i) if (i < mate_[i]) leaders.push_back(i);
    int m = (int)leaders.size();
    k = min(k, m);
    vector<int> pts;
    pts.reserve(2 * k);
    for (int t = 0; t < k; ++t) {
        int idx = t + rng.below(m - t);
        swap(leaders[t], leaders[idx]);
        int a = leaders[t];
        pts.push_back(a);
        pts.push_back(mate_[a]);
    }
    for (int t = (int)pts.size() - 1; t > 0; --t) swap(pts[t], pts[rng.below(t + 1)]);
    for (size_t t = 0; t + 1 < pts.size(); t += 2) {
        mate_[pts[t]] = pts[t + 1];
        mate_[pts[t + 1]] = pts[t];
    }
}

// Iterated local search: descend, kick, re-descend; keep the best.
void improve(const Grid& g) {
    buildNeighbours(g);
    descend();
    double best = totalCost();
    vector<int> bestMate = mate_;
    int rounds = (N <= 100) ? 300 : (N <= 2000) ? 60 : (N <= 20000) ? 12 : 4;
    int patience = (N <= 100) ? 60 : rounds / 2 + 1;
    int kickPairs = max(3, min(30, N / 33));
    SplitMix rng(0xC0FFEE123456789ULL);
    int sinceImprove = 0;
    for (int r = 0; r < rounds && sinceImprove < patience; ++r) {
        kick(kickPairs * (r % 5 == 4 ? 2 : 1), rng);
        descend();
        double c = totalCost();
        if (c < best - 1e-9) {
            best = c;
            bestMate = mate_;
            sinceImprove = 0;
        } else {
            mate_ = bestMate;
            ++sinceImprove;
        }
    }
    mate_ = bestMate;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N)) return 0;
    P.resize(N);
    for (int i = 0; i < N; ++i) cin >> P[i].x >> P[i].y;
    if (N == 0) { cout << "\n"; return 0; }
    mate_.assign(N, -1);
    if (N <= 22) {
        exactSolve();
    } else {
        vector<int> ids(N);
        iota(ids.begin(), ids.end(), 0);
        // N is even per the statement; the recursion preserves even
        // block sizes, so every block pairs up exactly.
        initialPair(std::move(ids));
        Grid g;
        g.build();
        improve(g);
    }
    vector<char> done(N, 0);
    bool first = true;
    for (int i = 0; i < N; ++i) {
        if (done[i]) continue;
        int j = mate_[i];
        done[i] = done[j] = 1;
        if (!first) cout << ' ';
        first = false;
        cout << i + 1 << ' ' << j + 1;
    }
    cout << '\n';
    return 0;
}
