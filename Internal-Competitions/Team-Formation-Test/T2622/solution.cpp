#include <vector>
#include <utility>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
using namespace std;

vector<int> play_round(vector<pair<int, int>> matches);

// ---------------- global state ----------------
static int gN = 0;
static vector<vector<int>> g_vic;      // g_vic[w]: players w has beaten, arrival order
static vector<vector<int>> g_appears;  // g_appears[x]: players who have beaten x
static vector<char> g_extracted;
static vector<vector<unsigned long long>> g_anc; // g_anc[x]: bitset of players known stronger than x
static bool g_useAnc = false;
static unordered_map<long long, int> g_pairWin;  // fallback for huge N: direct results only

static bool knownAbove(int a, int b) {  // is a known stronger than b?
    if (a == b) return false;
    if (g_useAnc) return (g_anc[b][a >> 6] >> (a & 63)) & 1ULL;
    return g_pairWin.count(((long long)a << 32) | (unsigned)b);
}
static int cmpKnown(int a, int b) {  // +1 a stronger, -1 b stronger, 0 unknown
    if (knownAbove(a, b)) return 1;
    if (knownAbove(b, a)) return -1;
    return 0;
}

// ---------------- ladder over a victim list ----------------
// Victims in arrival order v_1..v_m. C[i] = strongest of the first i victims,
// S[i] = second strongest of the first i. The champion chain C[] depends only on
// v_i vs C[i-1]; the successor chain S[] additionally on v_i vs S[i-1].
// Unknown comparisons are reported as blocking pairs (champion-blocking first).
struct Ladder {
    vector<int> vs;        // active victims, arrival order
    vector<int> C, S;      // per prefix, index 0 unused; S entry -3 = unknown
    int blockC = -1;       // prefix index where the C chain is blocked, -1 if none
    pair<int, int> pairC{-1, -1};
    pair<int, int> pairS{-1, -1};
    void recompute() {
        int m = (int)vs.size();
        C.assign(m + 1, -1);
        S.assign(m + 1, -1);
        blockC = -1;
        pairC = {-1, -1};
        pairS = {-1, -1};
        for (int i = 1; i <= m; i++) {
            int v = vs[i - 1];
            if (i == 1) { C[i] = v; S[i] = -1; continue; }
            if (blockC >= 0) { C[i] = -2; S[i] = -3; continue; }
            int c = cmpKnown(v, C[i - 1]);
            if (c == 0) {
                blockC = i;
                pairC = {v, C[i - 1]};
                C[i] = -2; S[i] = -3;
                continue;
            }
            if (c > 0) { C[i] = v; S[i] = C[i - 1]; continue; }
            C[i] = C[i - 1];
            if (S[i - 1] == -1) { S[i] = v; continue; }
            if (S[i - 1] == -3) { S[i] = -3; continue; }
            int c2 = cmpKnown(v, S[i - 1]);
            if (c2 == 0) {
                S[i] = -3;
                if (pairS.first < 0) pairS = {v, S[i - 1]};
            } else S[i] = (c2 > 0 ? v : S[i - 1]);
        }
    }
    int champion() const {
        if (vs.empty()) return -1;
        return blockC >= 0 ? -2 : C.back();
    }
    void pending(vector<pair<int, int>>& outC, vector<pair<int, int>>& outS) const {
        if (pairC.first >= 0) outC.push_back(pairC);
        if (pairS.first >= 0) outS.push_back(pairS);
    }
};

// ---------------- knockout over pool champions ----------------
struct Knock {
    vector<int> leaves;
    int P = 1;
    vector<int> champ = {-1, -1};
    void rebuild() {
        P = 1;
        while (P < (int)leaves.size()) P <<= 1;
        champ.assign(2 * P, -2);
        for (int i = 0; i < P; i++) champ[P + i] = (i < (int)leaves.size() ? leaves[i] : -1);
        for (int i = P - 1; i >= 1; --i) {
            int a = champ[2 * i], b = champ[2 * i + 1];
            if (a == -1) champ[i] = b;
            else if (b == -1) champ[i] = a;
            else if (a == -2 || b == -2) champ[i] = -2;
            else if (a == b) champ[i] = a;
            else if (knownAbove(a, b)) champ[i] = a;
            else if (knownAbove(b, a)) champ[i] = b;
            else champ[i] = -2;
        }
    }
    int champion() const { return champ.size() > 1 ? champ[1] : -1; }
    void pending(vector<pair<int, int>>& out) const {
        for (int i = 1; i < P; i++) if (champ[i] == -2) {
            int a = champ[2 * i], b = champ[2 * i + 1];
            if (a >= 0 && b >= 0 && a != b) out.push_back({a, b});
        }
    }
};

static vector<Ladder> g_trees;  // one ladder per player over its victim list
static vector<vector<int>> g_poolVs;  // frozen victim list of an extracted player
static vector<char> g_frozen;
static void rebuildTree(int y) {
    g_trees[y].vs.clear();
    const vector<int>& src = g_frozen[y] ? g_poolVs[y] : g_vic[y];
    for (int v : src) if (!g_extracted[v]) g_trees[y].vs.push_back(v);
    g_trees[y].recompute();
}

static void freezeList(int y) {
    g_frozen[y] = 1;
    g_poolVs[y] = g_vic[y];
    rebuildTree(y);
}

static void recordWin(int w, int l) {
    g_vic[w].push_back(l);
    g_appears[l].push_back(w);
    if (g_useAnc) {
        int W = (gN + 63) / 64;
        vector<unsigned long long> G = g_anc[w];
        G[w >> 6] |= 1ULL << (w & 63);
        // everyone below l (l and its transitive victims) gains G as ancestors
        vector<int> st = {l};
        vector<char> seen(gN, 0);
        while (!st.empty()) {
            int v = st.back(); st.pop_back();
            if (seen[v]) continue;
            seen[v] = 1;
            bool changed = false;
            for (int i = 0; i < W; i++) {
                unsigned long long nv = g_anc[v][i] | G[i];
                if (nv != g_anc[v][i]) { g_anc[v][i] = nv; changed = true; }
            }
            if (changed) for (int u : g_vic[v]) st.push_back(u);
        }
    } else {
        g_pairWin[((long long)w << 32) | (unsigned)l] = 1;
    }
    rebuildTree(w);
}

// ---------------- main ----------------
vector<int> chess_tournament(int N, int R) {
    gN = N;
    g_vic.assign(N, {});
    g_appears.assign(N, {});
    g_extracted.assign(N, 0);
    g_useAnc = (N <= 8192);
    if (g_useAnc) g_anc.assign(N, vector<unsigned long long>((N + 63) / 64, 0ULL));
    g_pairWin.clear();
    g_trees.assign(N, Ladder());
    g_poolVs.assign(N, {});
    g_frozen.assign(N, 0);
    if (N == 1) return vector<int>{0};

    vector<int> ranks;
    vector<int> alive(N);
    for (int i = 0; i < N; i++) alive[i] = i;
    bool bracketDone = false;
    Knock poolKnock;
    bool poolBuilt = false;
    int rounds = 0;

    vector<int> detChamps;    // determined list champions of extracted players
    vector<int> blockedOwners;
    auto refreshPool = [&]() {
        detChamps.clear();
        blockedOwners.clear();
        for (int o : ranks) {
            int c = g_trees[o].champion();
            if (c == -2) blockedOwners.push_back(o);
            else if (c >= 0 && find(detChamps.begin(), detChamps.end(), c) == detChamps.end())
                detChamps.push_back(c);
        }
        poolBuilt = false;
        vector<int> leaves;
        for (int c : detChamps) {
            bool dom = false;
            for (int d : detChamps) if (d != c && knownAbove(d, c)) { dom = true; break; }
            if (!dom) leaves.push_back(c);
        }
        if (!leaves.empty()) {
            poolKnock.leaves = leaves;
            poolKnock.rebuild();
            poolBuilt = true;
        }
    };
    // c (a determined champion) is the pool maximum if it is known to be above
    // every other list's champion, or above a blocked list's owner, or above
    // every member a blocked list's champion could still turn out to be.
    auto tryExtractFast = [&]() -> int {
        refreshPool();
        for (int c : detChamps) {
            bool ok = true;
            for (int o : ranks) {
                int ch = g_trees[o].champion();
                if (ch == c || ch == -1) continue;
                if (ch >= 0) { if (!knownAbove(c, ch)) { ok = false; break; } continue; }
                if (knownAbove(c, o)) continue;
                const Ladder& L = g_trees[o];
                int bc = L.blockC;
                if (bc < 2 || !knownAbove(c, L.C[bc - 1])) { ok = false; break; }
                for (int i = bc; i <= (int)L.vs.size() && ok; i++) {
                    int v = L.vs[i - 1];
                    if (v != c && !knownAbove(c, v)) ok = false;
                }
                if (!ok) break;
            }
            if (ok) return c;
        }
        return -1;
    };

    while ((int)ranks.size() < R && rounds < 150) {
        // refresh every ladder from the current result set (cached champions go
        // stale as new results imply old pending pairs)
        for (int y = 0; y < N; y++) rebuildTree(y);
        // ---- resolution phase: extract everything already determined ----
        while (bracketDone && (int)ranks.size() < R) {
            int m = tryExtractFast();
            if (m < 0) break;
            ranks.push_back(m);
            g_extracted[m] = 1;
            freezeList(m);
            for (int y : g_appears[m]) rebuildTree(y);
        }
        if ((int)ranks.size() >= R) break;

        // ---- collect candidate matches in priority order ----
        vector<pair<int, int>> cand;
        vector<pair<int, int>> bPairs;
        vector<int> pairWinner;
        int byePlayer = -1;
        if (!bracketDone) {
            int pc = (int)alive.size() / 2;
            pairWinner.assign(pc, -1);
            for (int i = 0; i < pc; i++) {
                int a = alive[2 * i], b = alive[2 * i + 1];
                if (knownAbove(a, b)) pairWinner[i] = a;
                else if (knownAbove(b, a)) pairWinner[i] = b;
                else { bPairs.push_back({a, b}); cand.push_back({a, b}); }
            }
            if ((int)alive.size() % 2) byePlayer = alive.back();
        }
        if (bracketDone && poolBuilt) poolKnock.pending(cand);
        if (bracketDone) {
            // all unresolved pairs among plausible pool champions (determined
            // champions, blocked lists' blocking pair, known successors):
            // a maximal matching over these resolves hub players in parallel
            vector<int> cs = detChamps;
            for (int o : blockedOwners) {
                const Ladder& L = g_trees[o];
                cs.push_back(L.pairC.first);
                cs.push_back(L.pairC.second);
                // every suffix member could still become this list's champion
                if (L.blockC >= 2) {
                    cs.push_back(L.C[L.blockC - 1]);
                    for (int i = L.blockC; i <= (int)L.vs.size(); i++)
                        cs.push_back(L.vs[i - 1]);
                }
            }
            for (int o : ranks) {
                if (g_trees[o].champion() >= 0 && !g_trees[o].S.empty() && g_trees[o].S.back() >= 0)
                    cs.push_back(g_trees[o].S.back());
            }
            sort(cs.begin(), cs.end());
            cs.erase(unique(cs.begin(), cs.end()), cs.end());
            cs.erase(remove(cs.begin(), cs.end(), -1), cs.end());
            for (size_t i = 0; i < cs.size(); i++)
                for (size_t j = i + 1; j < cs.size(); j++)
                    if (!knownAbove(cs[i], cs[j]) && !knownAbove(cs[j], cs[i]))
                        cand.push_back({cs[i], cs[j]});
        }
        vector<pair<int, int>> pendC, pendS;
        for (int o : ranks) g_trees[o].pending(pendC, pendS);
        if (!bracketDone) {
            // lists of players still alive in the bracket are the future pool
            // lists: their ladder pairs outrank eliminated players' pairs
            vector<char> isAlive(N, 0);
            for (int p : alive) isAlive[p] = 1;
            for (int p : alive) g_trees[p].pending(pendC, pendS);
            for (int y = 0; y < N; y++) if (!g_extracted[y] && !isAlive[y]) g_trees[y].pending(pendC, pendS);
        } else {
            // only pool members' live lists can matter next (future owners)
            vector<char> inPool(N, 0);
            for (int o : ranks) for (int v : g_poolVs[o]) if (!g_extracted[v]) inPool[v] = 1;
            for (int y = 0; y < N; y++) if (inPool[y]) g_trees[y].pending(pendC, pendS);
        }
        cand.insert(cand.end(), pendC.begin(), pendC.end());
        cand.insert(cand.end(), pendS.begin(), pendS.end());
        // dedupe + drop already-decided pairs
        vector<pair<int, int>> uniq;
        {
            unordered_set<long long> seen;
            for (auto& p : cand) {
                if (knownAbove(p.first, p.second) || knownAbove(p.second, p.first)) continue;
                long long key = ((long long)min(p.first, p.second) << 32) | (unsigned)max(p.first, p.second);
                if (seen.insert(key).second) uniq.push_back(p);
            }
        }
        // greedy disjoint selection (priority = order in uniq)
        vector<char> used(N, 0);
        vector<pair<int, int>> sel;
        for (auto& p : uniq) {
            if (!used[p.first] && !used[p.second]) {
                used[p.first] = used[p.second] = 1;
                sel.push_back(p);
            }
        }
        if (sel.empty()) {
            if (!uniq.empty()) sel.push_back(uniq[0]);  // safety valve
            else break;                                  // nothing to do (should not happen)
        }
        vector<int> res = play_round(sel);
        rounds++;
        for (size_t i = 0; i < sel.size(); i++) {
            int w = res[i], l = (sel[i].first == w ? sel[i].second : sel[i].first);
            recordWin(w, l);
        }
        if (!bracketDone) {
            vector<int> nextAlive;
            int pc = (int)alive.size() / 2;
            size_t played = 0;
            for (int i = 0; i < pc; i++) {
                if (pairWinner[i] >= 0) nextAlive.push_back(pairWinner[i]);
                else { nextAlive.push_back(res[played]); played++; }
            }
            if (byePlayer >= 0) nextAlive.push_back(byePlayer);
            alive = nextAlive;
            if ((int)alive.size() == 1) {
                bracketDone = true;
                ranks.push_back(alive[0]);
                g_extracted[alive[0]] = 1;
                freezeList(alive[0]);
            }
        }
    }
    // safety padding (should not happen within the round cap for the subtask sizes)
    for (int i = 0; (int)ranks.size() < R && i < N; i++)
        if (!g_extracted[i]) { ranks.push_back(i); g_extracted[i] = 1; }
    return ranks;
}
