// NP1913 - Numbers on a Tree
// Each number travels along the unique tree path from its start node
// to its final node, crossing the path's edges in order; when an
// edge is deleted the numbers at its endpoints swap, so every edge
// is crossed by exactly one number in each direction, and deletion
// times increase along every number's path. At any node, the
// incident edges are deleted in a total order and numbers flow
// through the node from each edge to the next one in that order; so
// the in/out edge pairs of fixed numbers form disjoint chains
// ("blocks") on the incident edges of each node.
//
// Fix the numbers in increasing order. State: the partial order <
// on edges forced so far (path chains, plus endpoint fans: a fixed
// number's first edge precedes every other edge at its start node,
// and its last edge follows every other edge at its destination),
// maintained as bitset reachability, and the block partition of
// every node's incident edges. A candidate path e_1..e_L for the
// next number is feasible iff:
//   - no e_t is crossed in the travelling direction by an earlier
//     number (direction slots are exclusive);
//   - (A) adding the chain e_1 < ... < e_L creates no cycle: no e_b
//     reaches an earlier e_a in the existing order;
//   - (start) the block of e_1 at the start node can be first: no
//     outside incident edge reaches any of its members;
//   - (merge) at every intermediate node, the blocks of the in-edge
//     and out-edge can be merged: neither reaches the other's
//     members, and no third incident edge is forced between them
//     in either direction;
//   - (end) the block of e_L at the destination can be last: none
//     of its members reaches an outside incident edge;
//   - the destination is no earlier number's destination.
// A DFS from the start node with these checks reaches exactly the
// feasible destinations; the smallest is chosen, its path's slots
// are claimed, its blocks merged, and its chain and endpoint fans
// are added to the order. Validated against exhaustive enumeration
// of deletion orders on small trees.
#include <bits/stdc++.h>
using namespace std;

int n, V, Wd;
vector<vector<pair<int, int>>> adj; // (to, edge id)
vector<int> eU, eV;
vector<vector<unsigned long long>> reach_, revReach_, incBits;
vector<array<int, 2>> slotOwner;
vector<char> destTaken;
vector<unsigned long long> pathBits;
int bestDest;
// Rooted-tree data for the destination search prune: subMin[u] /
// upMin[u] are the smallest not-yet-taken node ids in u's subtree /
// outside it; a branch whose minimum is >= bestDest cannot improve
// the answer and is skipped.
vector<int> parentTree, depthT, subMin, upMin;
vector<vector<int>> treeChildren;

struct Block {
    vector<unsigned long long> members, reachU, revU;
    bool alive = true;
};
vector<Block> blocks;
vector<array<int, 2>> blockOf; // per edge: block at eU side [0], at eV side [1]

int sideAt(int e, int u) { return eU[e] == u ? 0 : 1; }

bool anyAnd3(const vector<unsigned long long> &a, const vector<unsigned long long> &b,
             const vector<unsigned long long> &c) {
    for (int i = 0; i < Wd; i++) if (a[i] & b[i] & c[i]) return true;
    return false;
}
bool anyAndNot(const vector<unsigned long long> &a, const vector<unsigned long long> &b,
               const vector<unsigned long long> &notc) {
    for (int i = 0; i < Wd; i++) if (a[i] & b[i] & ~notc[i]) return true;
    return false;
}

void dfs(int u, int parentEdge, int src) {
    for (auto [w, eid] : adj[u]) {
        if (eid == parentEdge) continue;
        int branchMin = (parentTree[w] == u) ? subMin[w] : upMin[u];
        if (branchMin >= bestDest) continue;
        int dir = (eU[eid] == u) ? 0 : 1;
        if (slotOwner[eid][dir] != 0) continue;
        if (anyAnd3(reach_[eid], pathBits, pathBits)) continue;    // (A)
        const Block &blkE_U = blocks[blockOf[eid][sideAt(eid, u)]];
        if (parentEdge == -1) {
            // (start): no outside incident edge reaches blkE_U's members
            if (anyAndNot(blkE_U.revU, incBits[src], blkE_U.members)) continue;
        } else {
            const Block &blkP = blocks[blockOf[parentEdge][sideAt(parentEdge, u)]];
            const Block &blkE = blkE_U;
            if (&blkP == &blkE) continue;
            if (anyAnd3(blkE.reachU, blkP.members, blkP.members)) continue; // B reaches A
            bool bad = false;                                               // between, both ways
            for (int i = 0; i < Wd && !bad; i++) {
                unsigned long long outside = ~(blkP.members[i] | blkE.members[i]);
                if ((blkP.reachU[i] & blkE.revU[i] & incBits[u][i] & outside) ||
                    (blkE.reachU[i] & blkP.revU[i] & incBits[u][i] & outside)) bad = true;
            }
            if (bad) continue;
        }
        if (!destTaken[w]) {
            const Block &blkW = blocks[blockOf[eid][sideAt(eid, w)]];
            if (!anyAndNot(blkW.reachU, incBits[w], blkW.members))   // (end)
                bestDest = min(bestDest, w);
        }
        pathBits[eid >> 6] |= (1ULL << (eid & 63));
        dfs(w, eid, src);
        pathBits[eid >> 6] &= ~(1ULL << (eid & 63));
    }
}

void clearSelfBits() {
    for (int x = 0; x < V; x++) {
        reach_[x][x >> 6] &= ~(1ULL << (x & 63));
        revReach_[x][x >> 6] &= ~(1ULL << (x & 63));
    }
}

// Add the chain ch[0] < ch[1] < ... to the edge order.
void addChain(const vector<int> &ch) {
    int L = (int)ch.size();
    if (L <= 1) return;
    vector<vector<unsigned long long>> U(L, vector<unsigned long long>(Wd, 0)),
        PD(L, vector<unsigned long long>(Wd, 0)), Xa(L, vector<unsigned long long>(Wd, 0));
    for (int a = L - 1; a >= 0; a--) {
        int e = ch[a];
        U[a] = reach_[e];
        U[a][e >> 6] |= (1ULL << (e & 63));
        if (a + 1 < L) for (int i = 0; i < Wd; i++) U[a][i] |= U[a + 1][i];
    }
    for (int a = 0; a < L; a++) {
        int e = ch[a];
        if (a) PD[a] = PD[a - 1];
        for (int i = 0; i < Wd; i++) PD[a][i] |= revReach_[e][i];
        PD[a][e >> 6] |= (1ULL << (e & 63));
    }
    vector<unsigned long long> covered(Wd, 0);
    for (int a = 0; a < L; a++) {
        int e = ch[a];
        for (int i = 0; i < Wd; i++) { Xa[a][i] = revReach_[e][i] & ~covered[i]; covered[i] |= Xa[a][i]; }
    }
    for (int a = 0; a < L; a++) {
        int e = ch[a];
        reach_[e] = U[a];
        for (int i = 0; i < Wd; i++) {
            unsigned long long word = Xa[a][i];
            while (word) {
                int x = i * 64 + __builtin_ctzll(word);
                word &= word - 1;
                if (x < V) for (int j = 0; j < Wd; j++) reach_[x][j] |= U[a][j];
            }
        }
    }
    vector<int> amax(V, -1);
    vector<unsigned long long> coveredY(Wd, 0);
    for (int a = L - 1; a >= 0; a--) {
        for (int i = 0; i < Wd; i++) {
            unsigned long long word = U[a][i] & ~coveredY[i];
            coveredY[i] |= U[a][i];
            while (word) {
                int y = i * 64 + __builtin_ctzll(word);
                word &= word - 1;
                if (y < V) amax[y] = a;
            }
        }
    }
    for (int y = 0; y < V; y++) if (amax[y] >= 0)
        for (int i = 0; i < Wd; i++) revReach_[y][i] |= PD[amax[y]][i];
    clearSelfBits();
}

// Add arcs from src edge e1 to every other edge incident to node s.
void addFanOut(int e1, int s) {
    vector<unsigned long long> Sout(Wd, 0), Rp(Wd, 0);
    for (auto [to, f] : adj[s]) {
        if (f == e1) continue;
        Sout[f >> 6] |= (1ULL << (f & 63));
        for (int i = 0; i < Wd; i++) Sout[i] |= reach_[f][i];
    }
    Rp[e1 >> 6] |= (1ULL << (e1 & 63));
    for (int i = 0; i < Wd; i++) Rp[i] |= revReach_[e1][i];
    for (int i = 0; i < Wd; i++) {
        unsigned long long word = Rp[i];
        while (word) {
            int x = i * 64 + __builtin_ctzll(word);
            word &= word - 1;
            if (x < V) for (int j = 0; j < Wd; j++) reach_[x][j] |= Sout[j];
        }
    }
    for (int i = 0; i < Wd; i++) {
        unsigned long long word = Sout[i];
        while (word) {
            int y = i * 64 + __builtin_ctzll(word);
            word &= word - 1;
            if (y < V) for (int j = 0; j < Wd; j++) revReach_[y][j] |= Rp[j];
        }
    }
    clearSelfBits();
}

// Add arcs from every other edge incident to node v to edge eL.
void addFanIn(int eL, int v) {
    vector<unsigned long long> Sq(Wd, 0), Rq(Wd, 0);
    Sq[eL >> 6] |= (1ULL << (eL & 63));
    for (int i = 0; i < Wd; i++) Sq[i] |= reach_[eL][i];
    for (auto [to, f] : adj[v]) {
        if (f == eL) continue;
        Rq[f >> 6] |= (1ULL << (f & 63));
        for (int i = 0; i < Wd; i++) Rq[i] |= revReach_[f][i];
    }
    for (int i = 0; i < Wd; i++) {
        unsigned long long word = Rq[i];
        while (word) {
            int x = i * 64 + __builtin_ctzll(word);
            word &= word - 1;
            if (x < V) for (int j = 0; j < Wd; j++) reach_[x][j] |= Sq[j];
        }
    }
    for (int i = 0; i < Wd; i++) {
        unsigned long long word = Sq[i];
        while (word) {
            int y = i * 64 + __builtin_ctzll(word);
            word &= word - 1;
            if (y < V) for (int j = 0; j < Wd; j++) revReach_[y][j] |= Rq[j];
        }
    }
    clearSelfBits();
}

void recomputeBlockUnions() {
    for (auto &b : blocks) {
        if (!b.alive) continue;
        fill(b.reachU.begin(), b.reachU.end(), 0);
        fill(b.revU.begin(), b.revU.end(), 0);
        for (int i = 0; i < Wd; i++) {
            unsigned long long word = b.members[i];
            while (word) {
                int e = i * 64 + __builtin_ctzll(word);
                word &= word - 1;
                if (e < V) {
                    for (int j = 0; j < Wd; j++) {
                        b.reachU[j] |= reach_[e][j];
                        b.revU[j] |= revReach_[e][j];
                    }
                }
            }
        }
    }
}

// Merge block bb into block ba at node u (both contain their edge's
// side at u); member edges of bb get their blockOf at u updated.
void mergeBlocks(int ba, int bb, int u) {
    if (ba == bb) return;
    Block &A = blocks[ba];
    Block &B = blocks[bb];
    for (int i = 0; i < Wd; i++) {
        unsigned long long word = B.members[i];
        while (word) {
            int e = i * 64 + __builtin_ctzll(word);
            word &= word - 1;
            if (e < V) blockOf[e][sideAt(e, u)] = ba;
        }
        A.members[i] |= B.members[i];
    }
    B.alive = false;
}

int main() {
    if (!freopen("tree.in", "r", stdin)) return 0;
    if (!freopen("tree.out", "w", stdout)) return 0;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        cin >> n;
        vector<int> startNode(n + 1);
        for (int i = 1; i <= n; i++) cin >> startNode[i];
        adj.assign(n + 1, {});
        eU.assign(max(1, n - 1), 0);
        eV.assign(max(1, n - 1), 0);
        for (int e = 0; e < n - 1; e++) {
            int x, y;
            cin >> x >> y;
            eU[e] = x; eV[e] = y;
            adj[x].push_back({y, e});
            adj[y].push_back({x, e});
        }
        if (n == 1) { cout << 1 << "\n"; continue; }
        V = n - 1;
        Wd = (V + 63) / 64;
        reach_.assign(V, vector<unsigned long long>(Wd, 0));
        revReach_.assign(V, vector<unsigned long long>(Wd, 0));
        incBits.assign(n + 1, vector<unsigned long long>(Wd, 0));
        for (int e = 0; e < V; e++) {
            incBits[eU[e]][e >> 6] |= (1ULL << (e & 63));
            incBits[eV[e]][e >> 6] |= (1ULL << (e & 63));
        }
        slotOwner.assign(V, {0, 0});
        destTaken.assign(n + 1, 0);
        pathBits.assign(Wd, 0);
        blocks.clear();
        blockOf.assign(V, {0, 0});
        for (int e = 0; e < V; e++) {
            for (int s = 0; s < 2; s++) {
                Block b;
                b.members.assign(Wd, 0);
                b.reachU.assign(Wd, 0);
                b.revU.assign(Wd, 0);
                b.members[e >> 6] |= (1ULL << (e & 63));
                blockOf[e][s] = (int)blocks.size();
                blocks.push_back(std::move(b));
            }
        }
        // Root the tree at 1 for the search prune.
        parentTree.assign(n + 1, 0);
        depthT.assign(n + 1, 0);
        treeChildren.assign(n + 1, {});
        {
            vector<int> st = {1};
            parentTree[1] = -1;
            vector<int> order;
            while (!st.empty()) {
                int u = st.back(); st.pop_back();
                order.push_back(u);
                for (auto [w, eid] : adj[u]) if (w != parentTree[u]) {
                    parentTree[w] = u;
                    depthT[w] = depthT[u] + 1;
                    treeChildren[u].push_back(w);
                    st.push_back(w);
                }
            }
        }
        subMin.assign(n + 1, 0);
        upMin.assign(n + 1, 0);
        const int INFLL = n + 5;
        vector<int> P(n + 1, 0);
        vector<int> parentNode(n + 1), parentEdge(n + 1);
        for (int i = 1; i <= n; i++) {
            int s = startNode[i];
            // Refresh subtree / outside minima of not-yet-taken nodes.
            {
                vector<int> order;
                order.reserve(n);
                vector<int> st = {1};
                while (!st.empty()) {
                    int u = st.back(); st.pop_back();
                    order.push_back(u);
                    for (int c : treeChildren[u]) st.push_back(c);
                }
                for (int k = n - 1; k >= 0; k--) {
                    int u = order[k];
                    int m = destTaken[u] ? INFLL : u;
                    for (int c : treeChildren[u]) m = min(m, subMin[c]);
                    subMin[u] = m;
                }
                upMin[1] = INFLL;
                vector<int> pref, suff;
                for (int k = 0; k < n; k++) {
                    int u = order[k];
                    const auto &ch = treeChildren[u];
                    int deg = (int)ch.size();
                    pref.assign(deg + 1, INFLL);
                    suff.assign(deg + 1, INFLL);
                    for (int j = 0; j < deg; j++) pref[j + 1] = min(pref[j], subMin[ch[j]]);
                    for (int j = deg - 1; j >= 0; j--) suff[j] = min(suff[j + 1], subMin[ch[j]]);
                    int base = min(destTaken[u] ? INFLL : u, upMin[u]);
                    for (int j = 0; j < deg; j++)
                        upMin[ch[j]] = min(base, min(pref[j], suff[j + 1]));
                }
            }
            recomputeBlockUnions();
            bestDest = INT_MAX;
            dfs(s, -1, s);
            int v = bestDest;
            P[i] = v;
            destTaken[v] = 1;
            // Unique path s -> v.
            fill(parentNode.begin(), parentNode.end(), -1);
            vector<int> stack = {s};
            parentNode[s] = s;
            while (!stack.empty()) {
                int u = stack.back(); stack.pop_back();
                if (u == v) break;
                for (auto [w, eid] : adj[u]) if (parentNode[w] == -1) {
                    parentNode[w] = u; parentEdge[w] = eid; stack.push_back(w);
                }
            }
            vector<int> pathNodes = {v};
            vector<int> pathEdges;
            for (int cur = v; cur != s; ) {
                int eid = parentEdge[cur], pu = parentNode[cur];
                int dir = (eU[eid] == pu) ? 0 : 1;
                slotOwner[eid][dir] = i;
                pathEdges.push_back(eid);
                pathNodes.push_back(pu);
                cur = pu;
            }
            reverse(pathEdges.begin(), pathEdges.end());
            reverse(pathNodes.begin(), pathNodes.end());
            // Merge blocks at intermediate nodes.
            for (size_t t = 1; t + 1 < pathNodes.size(); t++) {
                int u = pathNodes[t];
                int ba = blockOf[pathEdges[t - 1]][sideAt(pathEdges[t - 1], u)];
                int bb = blockOf[pathEdges[t]][sideAt(pathEdges[t], u)];
                mergeBlocks(ba, bb, u);
            }
            addChain(pathEdges);
            if ((int)adj[s].size() > 1) addFanOut(pathEdges[0], s);
            if ((int)adj[v].size() > 1) addFanIn(pathEdges.back(), v);
        }
        for (int i = 1; i <= n; i++) {
            if (i > 1) cout << ' ';
            cout << P[i];
        }
        cout << "\n";
    }
    return 0;
}
