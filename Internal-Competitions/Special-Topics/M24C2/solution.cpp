// M24C2 Magic Cards (IOI 2022).
// The assistant sees K distinct cards from 1..N, discards one
// and returns the other K-1 in a chosen order; the magician
// must name the discarded card. Cards are 0-based internally.
//
// Strategy (two modes, both sides compute the same one at init):
//
// Mode MIN (used whenever N <= 2*(K-1)!; proven exact there):
//   Let F = (K-1)!. The magician decodes a tuple as
//       d = (min(S') + 1 + rank(tuple)) mod N,
//   where S' is the shown set and rank is the lexicographic
//   rank of the shown order among all orderings of S'.
//   The assistant, given S with m = min(S): if some d in S, d != m,
//   lies at cyclic distance <= F from m, it discards such a d and
//   shows S\{d} in the ordering of rank dist(m, d) - 1 (the
//   anchor min(S') = m is unchanged). Otherwise it discards m
//   itself: then every other card is at distance > F from m,
//   which for N <= 2F forces dist(min(S\{m}), m) <= F - 1... in
//   fact <= F, so rank dist - 1 works with anchor min(S').
//   (Proof: if a' = min(S\{m}) > m then dist(a', m) =
//   N - (a' - m) <= N - F - 1 <= F - 1; if a' < m then
//   dist(a', m) = m - a' <= N - F - 1 <= F - 1.)
//
// Mode MATCH (small decks outside the MIN range): both sides
//   run the same deterministic Hopcroft-Karp matching between
//   K-sets and ordered (K-1)-tuples (a tuple is adjacent to the
//   K-sets that contain its set) at init; the assistant shows
//   the tuple matched to its set, the magician inverts the
//   matching. A matching covering all K-sets exists whenever
//   K! >= N - K + 1 (the counting bound), and the algorithm
//   verifies coverage; uncovered sets fall back to Mode MIN.
#include <bits/stdc++.h>
using namespace std;

static int N_, K_;
static long long FACT_[12];
static int MODE_; // 0 = MIN, 1 = MATCH

// ---------- rank / unrank of an ordering of a sorted set ----------
static long long rankOf(const vector<int>& tup, const vector<int>& sortedSet) {
    vector<int> elems = sortedSet;
    long long rho = 0;
    for (int c : tup) {
        int idx = lower_bound(elems.begin(), elems.end(), c) - elems.begin();
        rho += idx * FACT_[elems.size() - 1];
        elems.erase(elems.begin() + idx);
    }
    return rho;
}
static vector<int> unrankOf(long long rho, vector<int> elems) {
    vector<int> out;
    while (!elems.empty()) {
        long long f = FACT_[elems.size() - 1];
        int idx = (int)(rho / f);
        rho %= f;
        out.push_back(elems[idx]);
        elems.erase(elems.begin() + idx);
    }
    return out;
}

// ---------- Mode MIN ----------
static vector<int> choose_MIN(const vector<int>& cards0) {
    vector<int> S = cards0;
    sort(S.begin(), S.end());
    long long F = FACT_[K_ - 1];
    int m = S[0];
    int bestD = -1; long long bestDist = LLONG_MAX;
    for (int d : S) {
        if (d == m) continue;
        long long dist = (d - m + N_) % N_;
        if (dist <= F && dist < bestDist) { bestDist = dist; bestD = d; }
    }
    vector<int> rest;
    long long rho;
    if (bestD >= 0) {
        for (int x : S) if (x != bestD) rest.push_back(x);
        rho = bestDist - 1;
    } else {
        // discard m itself; anchor becomes min of the rest
        rest.assign(S.begin() + 1, S.end());
        int a2 = rest[0];
        long long dist = (m - a2 + N_) % N_; // cyclic distance a2 -> m
        rho = dist - 1;
        if (rho < 0) rho = 0;                // only if dist == 0 (impossible)
        if (rho >= F) rho = F - 1;           // outside proven range: clamp
    }
    return unrankOf(rho, rest);
}
static int find_MIN(const vector<int>& cards0) {
    vector<int> S = cards0;
    sort(S.begin(), S.end());
    int a = S[0];
    long long rho = rankOf(cards0, S);
    return (int)((a + 1 + rho) % N_);
}

// ---------- Mode MATCH ----------
static unordered_map<string, vector<int>> setToTuple; // assistant side
static unordered_map<string, int> tupleToD;           // magician side
static string keyOf(const vector<int>& v) {
    string s;
    s.resize(v.size() * 2);
    for (size_t i = 0; i < v.size(); i++) {
        s[2 * i] = char(v[i] & 255);
        s[2 * i + 1] = char((v[i] >> 8) & 255);
    }
    return s;
}
static bool buildMatching() {
    // enumerate (K-1)-sets and K-sets in lexicographic order
    vector<vector<int>> subSets, sets;
    vector<int> cur;
    function<void(int, int, vector<vector<int>>&)> gen = [&](int start, int need, vector<vector<int>>& out) {
        if (need == 0) { out.push_back(cur); return; }
        for (int x = start; x <= N_ - need; x++) {
            cur.push_back(x); gen(x + 1, need - 1, out); cur.pop_back();
        }
    };
    gen(0, K_ - 1, subSets);
    gen(0, K_, sets);
    unordered_map<string, int> subIndex;
    for (int i = 0; i < (int)subSets.size(); i++) subIndex[keyOf(subSets[i])] = i;
    long long perSub = FACT_[K_ - 1];
    long long R = (long long)subSets.size() * perSub; // tuples
    int L = sets.size();
    // adjacency: set i -> tuple ids (subIdx * perSub + rank)
    vector<vector<int>> adj(L);
    vector<int> rest;
    for (int i = 0; i < L; i++) {
        for (int d : sets[i]) {
            rest.clear();
            for (int x : sets[i]) if (x != d) rest.push_back(x);
            long long base = (long long)subIndex[keyOf(rest)] * perSub;
            for (long long r = 0; r < perSub; r++) adj[i].push_back((int)(base + r));
        }
    }
    // Hopcroft-Karp
    vector<int> pairU(L, -1), pairV((size_t)R, -1), dist(L);
    auto bfs = [&]() -> bool {
        queue<int> q;
        for (int u = 0; u < L; u++) {
            if (pairU[u] < 0) { dist[u] = 0; q.push(u); }
            else dist[u] = -1;
        }
        bool found = false;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                int pu = pairV[v];
                if (pu >= 0 && dist[pu] < 0) { dist[pu] = dist[u] + 1; q.push(pu); }
                if (pu < 0) found = true;
            }
        }
        return found;
    };
    function<bool(int)> dfs = [&](int u) -> bool {
        for (int v : adj[u]) {
            int pu = pairV[v];
            if (pu < 0 || (dist[pu] == dist[u] + 1 && dfs(pu))) {
                pairU[u] = v; pairV[v] = u; return true;
            }
        }
        dist[u] = -1;
        return false;
    };
    int matching = 0;
    while (bfs()) {
        for (int u = 0; u < L; u++)
            if (pairU[u] < 0 && dfs(u)) matching++;
    }
    if (matching < L) return false; // incomplete: caller falls back
    for (int i = 0; i < L; i++) {
        int v = pairU[i];
        int subIdx = (int)(v / perSub);
        long long r = v % perSub;
        vector<int> tup = unrankOf(r, subSets[subIdx]);
        int d = -1;
        for (int x : sets[i]) {
            bool inSub = binary_search(subSets[subIdx].begin(), subSets[subIdx].end(), x);
            if (!inSub) d = x;
        }
        setToTuple[keyOf(sets[i])] = tup;
        tupleToD[keyOf(tup)] = d;
    }
    return true;
}

static long long binomCap(int n, int k, long long cap) {
    if (k < 0 || k > n) return 0;
    __int128 r = 1;
    for (int i = 1; i <= k; i++) {
        r = r * (n - k + i) / i;
        if (r > cap) return cap + 1;
    }
    return (long long)r;
}

static void init_common(int N, int K) {
    N_ = N; K_ = K;
    FACT_[0] = 1;
    for (int i = 1; i < 12; i++) FACT_[i] = FACT_[i - 1] * i;
    MODE_ = 0;
    long long F = FACT_[K - 1];
    if (N <= 2 * F) { MODE_ = 0; return; }
    long long sets = binomCap(N, K, 200000);
    long long tuples = binomCap(N, K - 1, 3000000) * F;
    __int128 edges = (__int128)binomCap(N, K, 200000) * FACT_[K];
    if (sets <= 200000 && tuples <= 3000000 && edges <= (__int128)60000000) {
        if (buildMatching()) { MODE_ = 1; return; }
    }
    MODE_ = 0; // heuristic fallback outside the proven range
}

void init_assistant(int N, int K) { init_common(N, K); }
void init_magician(int N, int K) { init_common(N, K); }

vector<int> choose_cards(vector<int> cards) {
    for (int& c : cards) c -= 1;
    vector<int> out;
    if (MODE_ == 1) {
        vector<int> key = cards;
        sort(key.begin(), key.end());
        auto it = setToTuple.find(keyOf(key));
        if (it != setToTuple.end()) out = it->second;
        else out = choose_MIN(cards);
    } else out = choose_MIN(cards);
    for (int& c : out) c += 1;
    return out;
}
int find_discarded_card(vector<int> cards) {
    for (int& c : cards) c -= 1;
    int d;
    if (MODE_ == 1) {
        auto it = tupleToD.find(keyOf(cards));
        if (it != tupleToD.end()) d = it->second;
        else d = find_MIN(cards);
    } else d = find_MIN(cards);
    return d + 1;
}
