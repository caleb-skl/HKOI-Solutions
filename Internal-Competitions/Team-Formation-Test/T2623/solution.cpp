#include <vector>
#include <unordered_map>
using namespace std;

// T2623 Peacock Aviary (zip variant).
//
// F(u) = set of types Alice can force the downward walk to visit from u:
//   F(u) = {T[u]} u (union of F(children))      if C[u] = 0 (Alice)
//   F(u) = {T[u]} u (intersection of F(children)) if C[u] = 1 (Bob), u not a leaf
//   F(leaf) = {T[leaf]}
// The answer for a day is |F(root)|; point updates change one T[x] per day.
//
// Method: dynamic maintenance of |F(root)| under point updates.
//  * Only "core" nodes (root, leaves, branching nodes) carry state. A maximal
//    chain of single-child nodes between core parent p and core node u
//    telescopes: the child direction of p effectively offers F(u) plus the
//    multiset S[u] of types sitting on the chain (kept as a frequency map).
//  * For every core node u we keep cnt[u][t] = number of core-children c with
//    t in Feff(c) = F(c) u S[c] (sparse hash map). Then
//      t in F(u)  <=>  t = T[u], or (Alice) cnt[u][t] > 0,
//                                  or (Bob)   cnt[u][t] = #core-children of u.
//  * An update flips membership of at most two types (old/new) at one node;
//    flips propagate up the core tree, each step O(1), stopping as soon as a
//    flip is absorbed (chain already supplies the type, parent already has it
//    via its own type, or a counter does not cross its threshold).
// Build inserts every node's type once (all flips are off->on), costing
// O(N + sum over core u of |F(u)|) hash operations; an update costs O(number
// of membership flips it causes). Worst case is O(N) flips per update on
// adversarial trees (e.g. a caterpillar), but deep chains are compressed and
// typical propagations stop after O(1) core levels.

struct IntHash {
    static unsigned long long splitmix64(unsigned long long x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(int x) const {
        return splitmix64((unsigned long long)(unsigned int)x + 0x9e3779b97f4a7c15ULL);
    }
};

using Map = unordered_map<int, int, IntHash>;

static int mapGet(Map *m, int key) {
    if (!m) return 0;
    auto it = m->find(key);
    return it == m->end() ? 0 : it->second;
}
static void mapSet(Map *&m, int key, int val) {
    if (val == 0) {
        if (m) m->erase(key);
        return;
    }
    if (!m) m = new Map();
    (*m)[key] = val;
}

vector<int> count_peacocks(int N, int K, int Q, vector<int> P, vector<int> C,
                           vector<int> T, vector<int> X, vector<int> Y) {
    (void)K;
    vector<vector<int>> children(N);
    for (int i = 1; i < N; i++) children[P[i]].push_back(i);

    vector<char> isCore(N, 0);
    for (int i = 0; i < N; i++)
        if (i == 0 || (int)children[i].size() != 1) isCore[i] = 1;

    // cp[i] = nearest core ancestor of core node i; nca = nearest core ancestor.
    vector<int> nca(N, -1), cp(N, -1);
    for (int i = 1; i < N; i++) {
        nca[i] = isCore[P[i]] ? P[i] : nca[P[i]];
        if (isCore[i]) cp[i] = nca[i];
    }
    // downCore[i] = first core node at or below i (following single children).
    vector<int> downCore(N, -1);
    for (int i = N - 1; i >= 0; i--)
        downCore[i] = isCore[i] ? i : downCore[children[i][0]];

    vector<vector<int>> coreChildren(N);
    for (int i = 1; i < N; i++)
        if (isCore[i]) coreChildren[cp[i]].push_back(i);
    vector<int> degCore(N);
    for (int i = 0; i < N; i++) degCore[i] = (int)coreChildren[i].size();

    vector<Map *> cnt(N, nullptr);       // per core node: child-direction counts
    vector<Map *> chainFreq(N, nullptr); // per core node: types on the chain above it
    for (int i = 0; i < N; i++)
        if (!isCore[i]) {
            int u = downCore[i];
            mapSet(chainFreq[u], T[i], mapGet(chainFreq[u], T[i]) + 1);
        }

    vector<char> active(N, 0); // during build: own type already inserted
    long long answer = 0;      // current |F(root)| (<= K, fits int; long long for safety)

    auto combineContains = [&](int u, int t) -> bool {
        int c = mapGet(cnt[u], t);
        if (C[u] == 0) return c > 0;
        return degCore[u] > 0 && c == degCore[u];
    };
    auto containsF = [&](int u, int t) -> bool {
        return (active[u] && T[u] == t) || combineContains(u, t);
    };
    // cnt[p][t] += delta; returns true iff F(p)'s membership of t flipped.
    auto applyTo = [&](int p, int t, int delta) -> bool {
        int c0 = mapGet(cnt[p], t);
        int c1 = c0 + delta;
        mapSet(cnt[p], t, c1);
        if (active[p] && T[p] == t) return false;
        bool before = (C[p] == 0) ? (c0 > 0) : (degCore[p] > 0 && c0 == degCore[p]);
        bool after = (C[p] == 0) ? (c1 > 0) : (degCore[p] > 0 && c1 == degCore[p]);
        return before != after;
    };
    // F(u)'s membership of t flipped by delta: update answer, propagate up.
    auto flipF = [&](int u, int t, int delta) {
        int cur = u;
        while (true) {
            if (cur == 0) answer += delta;
            int p = cp[cur];
            if (p < 0) return;
            if (mapGet(chainFreq[cur], t) > 0) return; // chain above cur supplies t
            if (!applyTo(p, t, delta)) return;
            cur = p;
        }
    };

    // Build: process core nodes bottom-up (children have larger indices).
    // Seeding a core node's chain types counts its direction at the parent;
    // activating inserts its own type. All flips are off -> on.
    vector<int> coreNodes;
    for (int i = N - 1; i >= 0; i--)
        if (isCore[i]) coreNodes.push_back(i);
    for (int u : coreNodes) {
        if (u != 0 && chainFreq[u]) {
            int p = cp[u];
            // copy entries first: applyTo may propagate but never touches chainFreq[u]
            vector<pair<int, int>> entries(chainFreq[u]->begin(), chainFreq[u]->end());
            for (auto &e : entries)
                if (applyTo(p, e.first, +1)) flipF(p, e.first, +1);
        }
        if (!containsF(u, T[u])) flipF(u, T[u], +1);
        active[u] = 1;
    }

    vector<int> out(Q + 1);
    out[0] = (int)answer;
    for (int day = 0; day < Q; day++) {
        int x = X[day], b = Y[day], a = T[x];
        if (a != b) {
            if (isCore[x]) {
                if (!combineContains(x, a)) flipF(x, a, -1);
                if (!combineContains(x, b)) flipF(x, b, +1);
                T[x] = b;
            } else {
                int u = downCore[x];
                int p = cp[u];
                int fa = mapGet(chainFreq[u], a) - 1;
                mapSet(chainFreq[u], a, fa);
                if (fa == 0 && !containsF(u, a))
                    if (applyTo(p, a, -1)) flipF(p, a, -1);
                int fb = mapGet(chainFreq[u], b) + 1;
                mapSet(chainFreq[u], b, fb);
                if (fb == 1 && !containsF(u, b))
                    if (applyTo(p, b, +1)) flipF(p, b, +1);
                T[x] = b;
            }
        }
        out[day + 1] = (int)answer;
    }
    return out;
}
