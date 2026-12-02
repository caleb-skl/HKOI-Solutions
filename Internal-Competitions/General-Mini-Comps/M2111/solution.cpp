// M2111 Marshmallows
//
// N chefs stand at cells P_1 < ... < P_N of a row of W cells. One fork
// carries a marshmallow (raw or cooked). Only the holder ever acts, one
// action per second: Move one cell into an empty cell, Pass the fork to
// a chef in an adjacent cell, Cook at cell W (raw -> cooked), Swap at
// cell 1 (cooked -> raw). Optimal play always sends the fork straight
// to its current target: cell W while raw, cell 1 while cooked. The
// holder walks toward the target until it reaches it or stands next to
// the neighbouring chef in that direction, then passes; the receiver
// continues. Queries ask for the fork's cell and holder after T_i
// seconds, with T_i up to 1e9, so second-by-second simulation is out.
//
// The saving structure is in the gaps. Let g_i = pos[i+1]-pos[i]-1 be
// the empty cells between chefs i and i+1, L = pos[1]-1, R = W-pos[N].
// Watch one full round trip starting just after a Swap (so L = 0 and
// chef 1 holds the raw fork at cell 1):
//   Rightward leg: chefs act in order 1..N. When chef i acts, its right
//   gap is still the round-trip-start g_i (earlier chefs only changed
//   gaps to their own left), so chef i walks exactly g_i cells and
//   passes on; chef N walks R cells to cell W and cooks. Afterwards
//   L' = g_1, g'_i = g_{i+1} (i <= N-2), g'_{N-1} = R, R' = 0.
//   Leftward leg: chefs act in order N..1; symmetrically chef i walks
//   exactly g'_{i-1} cells (chef 1 walks L'), and afterwards every gap,
//   L and R are back to their round-trip-start values.
// So the chef positions at consecutive swaps are IDENTICAL: from the
// first swap on, the whole process is periodic. Each leg's walks total
// (sum of gaps) + margin = W - N seconds, plus N-1 passes and one end
// action, so the period is exactly 2*(W-N) + 2*(N-1) + 2 = 2W seconds.
//
// Algorithm: simulate event by event (a maximal walk is one segment,
// a pass/cook/swap is a 1-second segment) from t = 0 until the first
// Swap completes at time t_s, then simulate one round trip covering
// [t_s, t_s + 2W). Segments tile time contiguously with a fixed holder
// and a cell moving at velocity -1/0/+1, so any query is answered by
// binary search, reducing T >= t_s modulo 2W first. O(N) segments,
// O((N + Q) log N) time overall.
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Seg {
    ll t0;      // segment covers [t0, next segment's t0)
    int holder; // chef index (1-based) holding the fork throughout
    int cell;   // fork cell at time t0
    int vel;    // -1, 0 or +1: cell(t) = cell + vel * (t - t0)
};

struct Sim {
    int W, N;
    vector<int> pos; // 1-indexed chef positions
    int h;           // current holder (1-based)
    int s;           // 0 raw (target W), 1 cooked (target 1)
    ll t = 0;
    vector<Seg> segs;

    // Generate the next event (one walk, or one pass/cook/swap second),
    // appending its segment(s). Returns true iff a Swap just completed.
    bool step() {
        if (s == 0 && pos[h] == W) { // Cook
            segs.push_back({t, h, W, 0});
            ++t;
            s = 1;
            return false;
        }
        if (s == 1 && pos[h] == 1) { // Swap
            segs.push_back({t, h, 1, 0});
            ++t;
            s = 0;
            return true;
        }
        int d = (s == 0 ? 1 : -1);
        int limit = (d == 1) ? (h == N ? W : pos[h + 1] - 1)
                             : (h == 1 ? 1 : pos[h - 1] + 1);
        int k = (limit - pos[h]) * d; // cells the holder can walk, >= 0
        if (k > 0) {
            segs.push_back({t, h, pos[h], d});
            pos[h] = limit;
            t += k;
        }
        if (pos[h] == (d == 1 ? W : 1)) return false; // Cook/Swap is next
        // Blocked by the neighbouring chef: Pass (1 second).
        segs.push_back({t, h, pos[h], 0});
        ++t;
        h += d;
        return false;
    }
};

// State (fork cell, holder) at time T within the tiled segment list.
pair<int, int> stateAt(const vector<Seg>& segs, ll T) {
    int lo = 0, hi = (int)segs.size() - 1;
    while (lo < hi) { // last segment with t0 <= T
        int mid = (lo + hi + 1) / 2;
        if (segs[mid].t0 <= T) lo = mid;
        else hi = mid - 1;
    }
    const Seg& sg = segs[lo];
    return {sg.cell + sg.vel * (int)(T - sg.t0), sg.holder};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int W, N;
    if (!(cin >> W >> N)) return 0;
    Sim sim;
    sim.W = W;
    sim.N = N;
    sim.pos.assign(N + 2, 0);
    for (int i = 1; i <= N; ++i) cin >> sim.pos[i];
    int X, Y;
    cin >> X >> Y;
    sim.h = X;
    sim.s = Y;

    // Phase 1: transient, up to and including the first Swap.
    while (!sim.step()) {
    }
    ll tSwap = sim.t;
    vector<Seg> transient = std::move(sim.segs);
    sim.segs.clear();

    // Phase 2: exactly one round trip, [tSwap, tSwap + 2W).
    ll period = 2LL * W;
    while (sim.t < tSwap + period) sim.step();
    const vector<Seg>& cycle = sim.segs;

    int Q;
    cin >> Q;
    vector<ll> T(Q);
    for (int i = 0; i < Q; ++i) cin >> T[i];

    string out;
    for (int i = 0; i < Q; ++i) {
        pair<int, int> ans;
        if (T[i] < tSwap) ans = stateAt(transient, T[i]);
        else ans = stateAt(cycle, tSwap + (T[i] - tSwap) % period);
        out += to_string(ans.first) + ' ' + to_string(ans.second) + '\n';
    }
    cout << out;
    return 0;
}
