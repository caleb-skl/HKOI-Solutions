// M2354 Traveler's Mission
//
// Detours never help: adjusting power costs the same at every city,
// and leaving the S-E path only adds road constraints, so an optimal
// trip follows the simple path. Walk along the path maintaining
// f(p) = minimum energy spent to reach the current city with power p.
// Free adjustment at a city makes f 1-Lipschitz, and in fact f always
// keeps the "tent" shape f(p) = m + max(0, a - p, p - b): a flat
// bottom [a, b] at height m. Crossing one road (then re-adjusting)
// updates the tent by
//   l-type B: if B > b { m += B - b; a = b = B; } else if B > a a = B;
//   r-type B: if B < a { m += a - B; a = b = B; } else if B < b b = B;
// and the answer is the final m.
//
// For speed, a whole path segment is summarised by eight numbers.
// Reading the updates, a and b evolve independently as clamps
//   a -> clamp(a, La, Ra),        b -> clamp(b, Lb, Rb),
// and the added cost splits as MA(a) + MB(b) with single-ramp forms
//   MA(x) = max(Ka, x - Sa),      MB(x) = max(Kb, Sb - x).
// (Each l-road contributes to MB only, each r-road to MA only; the
// ramp regions of different roads are disjoint, which is what keeps
// a single ramp sufficient.) These descriptors compose associatively:
// with MA_G, MB_G the ramp functions of the second segment,
//   clamp bounds compose as clamps,
//   Ka' = Ka + MA_G(La),   Sa' = Sa - MA_G(Ra)   (Sa' = Sa_G if the
//   first segment has no r-road, i.e. Sa = +INF),
//   Kb' = Kb + MB_G(Rb),   Sb' = Sb + MB_G(Lb)   (Sb' = Sb_G if the
//   first segment has no l-road, i.e. Sb = -INF).
// Binary lifting over the rooted tree stores, per 2^k-edge jump, the
// descriptor in upward order and also in downward order (the same
// edges reversed — composition is not commutative, so the downward
// part LCA -> E needs its own table). Each query composes O(log N)
// descriptors, then answers max(Ka, P - Sa) + max(Kb, Sb - P).
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INFLL = (ll)2e18;

struct Seg {
    ll La, Ra, Ka, Sa;  // a -> clamp(a, La, Ra); cost_a(x) = max(Ka, x - Sa)
    ll Lb, Rb, Kb, Sb;  // b -> clamp(b, Lb, Rb); cost_b(x) = max(Kb, Sb - x)
};

static Seg identitySeg() {
    return {-INFLL, INFLL, 0, INFLL, -INFLL, INFLL, 0, -INFLL};
}
static Seg edgeSeg(char type, ll B) {
    if (type == 'l')  // a, b := max(., B); cost_b(x) = max(0, B - x)
        return {B, INFLL, 0, INFLL, B, INFLL, 0, B};
    // r-type: a, b := min(., B); cost_a(x) = max(0, x - B)
    return {-INFLL, B, 0, B, -INFLL, B, 0, -INFLL};
}
static ll clampv(ll x, ll L, ll R) { return min(max(x, L), R); }
static ll costA(const Seg& s, ll x) { return max(s.Ka, x - s.Sa); }
static ll costB(const Seg& s, ll x) { return max(s.Kb, s.Sb - x); }

// Descriptor of "first F, then G".
static Seg compose(const Seg& F, const Seg& G) {
    Seg D;
    D.La = clampv(F.La, G.La, G.Ra);
    D.Ra = clampv(F.Ra, G.La, G.Ra);
    D.Ka = F.Ka + costA(G, F.La);
    D.Sa = (F.Sa >= INFLL / 2) ? G.Sa : F.Sa - costA(G, F.Ra);
    D.Lb = clampv(F.Lb, G.Lb, G.Rb);
    D.Rb = clampv(F.Rb, G.Lb, G.Rb);
    D.Kb = F.Kb + costB(G, F.Rb);
    D.Sb = (F.Sb <= -INFLL / 2) ? G.Sb : F.Sb + costB(G, F.Lb);
    return D;
}

vector<ll> minimum_energy(int N, vector<int> U, vector<int> V, vector<char> T,
                          vector<int> B, int Q, vector<int> S, vector<int> E,
                          vector<int> P) {
    vector<vector<tuple<int, char, int>>> adj(N);
    for (int i = 0; i < N - 1; i++) {
        adj[U[i]].push_back({V[i], T[i], B[i]});
        adj[V[i]].push_back({U[i], T[i], B[i]});
    }
    const int LOG = 18;  // 2^17 > 1e5
    vector<array<int, 18>> up(N);
    vector<array<Seg, 18>> jump(N);      // 2^k edges upward, upward order
    vector<array<Seg, 18>> jumpDown(N);  // same edges, downward order
    vector<int> depth(N, 0);
    // Iterative DFS from root 0.
    vector<int> parent(N, -1);
    vector<Seg> edgeUp(N, identitySeg());
    vector<int> order;
    order.reserve(N);
    parent[0] = 0;
    vector<int> stack = {0};
    while (!stack.empty()) {
        int u = stack.back(); stack.pop_back();
        order.push_back(u);
        for (auto [v, t, b] : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            edgeUp[v] = edgeSeg(t, b);
            stack.push_back(v);
        }
    }
    for (int v = 0; v < N; v++) {
        up[v][0] = parent[v];
        jump[v][0] = edgeUp[v];
        jumpDown[v][0] = edgeUp[v];
    }
    for (int k = 1; k < LOG; k++) {
        for (int v = 0; v < N; v++) {
            int mid = up[v][k - 1];
            up[v][k] = up[mid][k - 1];
            jump[v][k] = compose(jump[v][k - 1], jump[mid][k - 1]);
            // Downward: top half (ancestor -> mid), then bottom half.
            jumpDown[v][k] = compose(jumpDown[mid][k - 1], jumpDown[v][k - 1]);
        }
    }
    vector<ll> ans(Q);
    for (int i = 0; i < Q; i++) {
        int s = S[i], e = E[i];
        // LCA by binary lifting on depth.
        int a = s, b = e;
        if (depth[a] < depth[b]) swap(a, b);
        for (int k = LOG - 1, d = depth[a] - depth[b]; k >= 0; k--)
            if (d & (1 << k)) a = up[a][k];
        int lca = a;
        if (a != b) {
            for (int k = LOG - 1; k >= 0; k--) {
                if (up[a][k] != up[b][k]) { a = up[a][k]; b = up[b][k]; }
            }
            lca = up[a][0];
        }
        // Upward part: s -> lca, blocks encountered in travel order.
        Seg seg = identitySeg();
        int v = s;
        for (int k = LOG - 1, d = depth[s] - depth[lca]; k >= 0; k--) {
            if (d & (1 << k)) { seg = compose(seg, jump[v][k]); v = up[v][k]; }
        }
        // Downward part: lca -> e; lift e up, prepending downward blocks.
        Seg down = identitySeg();
        v = e;
        for (int k = LOG - 1, d = depth[e] - depth[lca]; k >= 0; k--) {
            if (d & (1 << k)) { down = compose(jumpDown[v][k], down); v = up[v][k]; }
        }
        seg = compose(seg, down);
        ans[i] = costA(seg, P[i]) + costB(seg, P[i]);
    }
    return ans;
}
