// PL23F - Far-reaching Citations
// Papers form a forest: s_i = s_j + u_i (or s_i = u_i). Expanding
// every u_i into single characters gives a tree T (at most 1e5
// nodes); each node q stands for the prefix string str(q), and the
// papers whose string has str(q) as a prefix are exactly the papers
// ending in q's subtree. For a pattern p, the total number of
// occurrences of p over all papers equals
//   sum_q paperSubCount(q) * [p is a suffix of str(q)],
// so with Gend(q) = sum over all suffixes w of str(q) of occ_t(w)
// (occ_t = occurrences in t, counted per index pair of t), the
// answer is sum_q paperSubCount(q) * Gend(q).
//
// Gend for every tree node is computed with the suffix automaton
// (SAM) of t: occ(state) = endpos count, and
//   upSum(x) = sum over suffix-link ancestors u of x (incl. x) of
//              occ(u) * (len(u) - len(link(u))).
// Walking T from the root while scanning str(q) through the SAM
// (completed transitions with precomputed fallback lengths, so
// each tree edge is O(1)) gives, for the longest suffix of str(q)
// occurring in t, its state v and length L; then
//   Gend(q) = upSum(link(v)) + occ(v) * (L - len(link(v))).
#include <bits/stdc++.h>
using namespace std;

struct SAM {
    struct State {
        int len, link;
        int next[26];
        State(int l = 0) : len(l), link(-1) { memset(next, -1, sizeof next); }
    };
    vector<State> st;
    int last;
    SAM(int maxn = 0) { st.reserve(2 * maxn + 5); st.push_back(State(0)); last = 0; }
    void extend(int c) {
        int cur = (int)st.size();
        st.push_back(State(st[last].len + 1));
        int p = last;
        while (p != -1 && st[p].next[c] == -1) { st[p].next[c] = cur; p = st[p].link; }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = (int)st.size();
                st.push_back(State(st[p].len + 1));
                st[clone] = st[q];               // copies transitions and link
                st[clone].len = st[p].len + 1;
                while (p != -1 && st[p].next[c] == q) { st[p].next[c] = clone; p = st[p].link; }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }
};

string toString(unsigned __int128 x) {
    if (x == 0) return "0";
    string s;
    while (x > 0) { s.push_back(char('0' + int(x % 10))); x /= 10; }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    // Block tree: node 0 = root (empty string). Parents always get
    // smaller ids than children, so plain id order is topological.
    vector<int> tpar; tpar.push_back(-1);
    vector<int> tch;  tch.push_back(-1);
    vector<int> endCnt; endCnt.push_back(0);
    vector<int> endNode(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        int j; string u;
        cin >> j >> u;
        int cur = (j == 0) ? 0 : endNode[j];
        for (char ch : u) {
            int nid = (int)tpar.size();
            tpar.push_back(cur);
            tch.push_back(ch - 'a');
            endCnt.push_back(0);
            cur = nid;
        }
        endNode[i] = cur;
        endCnt[cur]++;
    }
    string t;
    cin >> t;
    int T = (int)t.size();

    SAM sam(T);
    vector<int> occPos; // state created by each character extension (last)
    for (char ch : t) { sam.extend(ch - 'a'); occPos.push_back(sam.last); }
    int sz = (int)sam.st.size();
    vector<int> occ(sz, 0);
    for (int v : occPos) occ[v] = 1;
    // Counting sort of states by len.
    int maxLen = 0;
    for (auto &s : sam.st) maxLen = max(maxLen, s.len);
    vector<int> cntLen(maxLen + 1, 0);
    for (auto &s : sam.st) cntLen[s.len]++;
    for (int i = 1; i <= maxLen; i++) cntLen[i] += cntLen[i - 1];
    vector<int> order(sz);
    for (int i = sz - 1; i >= 0; i--) order[--cntLen[sam.st[i].len]] = i;
    // order is increasing in len; propagate occ downwards.
    for (int i = sz - 1; i > 0; i--) {
        int v = order[i], p = sam.st[v].link;
        if (p >= 0) occ[p] += occ[v];
    }
    vector<long long> upSum(sz, 0);
    for (int i = 0; i < sz; i++) {
        int v = order[i], p = sam.st[v].link;
        long long linkLen = (p >= 0) ? sam.st[p].len : 0;
        upSum[v] = (long long)occ[v] * (sam.st[v].len - linkLen) + (p >= 0 ? upSum[p] : 0);
    }
    // Completed transitions: goLen == -1 -> direct (L+1); else set L = goLen.
    vector<array<int, 26>> goState(sz), goLen(sz);
    for (int i = 0; i < sz; i++) {
        int v = order[i], p = sam.st[v].link;
        for (int c = 0; c < 26; c++) {
            int nxt = sam.st[v].next[c];
            if (nxt != -1) {
                goState[v][c] = nxt; goLen[v][c] = -1;
            } else if (v == 0) {
                goState[v][c] = 0; goLen[v][c] = 0;
            } else if (goLen[p][c] == -1) {
                goState[v][c] = goState[p][c]; goLen[v][c] = sam.st[p].len + 1;
            } else {
                goState[v][c] = goState[p][c]; goLen[v][c] = goLen[p][c];
            }
        }
    }
    // Walk the block tree in id order.
    int V = (int)tpar.size();
    vector<int> stateDown(V, 0), lenDown(V, 0);
    vector<long long> Gend(V, 0);
    for (int node = 1; node < V; node++) {
        int p = tpar[node], c = tch[node];
        int v = stateDown[p], L = lenDown[p];
        int nv, nL;
        if (goLen[v][c] == -1) { nv = goState[v][c]; nL = L + 1; }
        else { nv = goState[v][c]; nL = goLen[v][c]; }
        stateDown[node] = nv; lenDown[node] = nL;
        if (nL > 0) {
            int link = sam.st[nv].link;
            long long linkLen = (link >= 0) ? sam.st[link].len : 0;
            long long up = (link >= 0) ? upSum[link] : 0;
            Gend[node] = up + (long long)occ[nv] * (nL - linkLen);
        }
    }
    vector<long long> sub(V, 0);
    for (int node = 0; node < V; node++) sub[node] = endCnt[node];
    for (int node = V - 1; node >= 1; node--) sub[tpar[node]] += sub[node];
    unsigned __int128 ans = 0;
    for (int node = 1; node < V; node++)
        if (Gend[node] && sub[node]) ans += (unsigned __int128)(unsigned long long)sub[node] * (unsigned long long)Gend[node];
    cout << toString(ans) << "\n";
    return 0;
}
