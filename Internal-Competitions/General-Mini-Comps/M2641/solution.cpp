#include <bits/stdc++.h>
using namespace std;

// Subtree Dictionary. Reads dict.in / writes dict.out when dict.in exists,
// otherwise uses stdin/stdout (for local testing).
//
// Method: Aho-Corasick automaton over the distinct node strings. For each
// query text T, walk the automaton and enumerate the distinct patterns
// occurring in T by following dictionary suffix links; the visited set is
// upward-closed along those links, so stopping at the first already-seen
// pattern is safe and each pattern is reported once per query. An Euler
// tour turns each subtree into a contiguous tin interval, and each pattern
// owns a sorted list of tin values of its nodes, so a query is a sum of
// binary-search counts.

struct ACNode {
    int next[26];
    int link;
    int out; // pattern id or -1
    ACNode() : link(0), out(-1) { memset(next, -1, sizeof next); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ifstream fin("dict.in");
    ofstream fout;
    istream* in = &cin;
    ostream* out = &cout;
    if (fin.good()) {
        in = &fin;
        fout.open("dict.out");
        out = &fout;
    }
    int N, Q;
    if (!((*in) >> N >> Q)) return 0;
    vector<vector<int>> child(N + 1);
    for (int i = 2; i <= N; i++) {
        int p;
        (*in) >> p;
        child[p].push_back(i);
    }
    vector<string> S(N + 1);
    for (int i = 1; i <= N; i++) (*in) >> S[i];
    vector<int> qx(Q);
    vector<string> qt(Q);
    for (int j = 0; j < Q; j++) (*in) >> qx[j] >> qt[j];

    // Euler tour (iterative): subtree = [tin, tout]
    vector<int> tin(N + 1), tout(N + 1), itidx(N + 1, 0);
    int timer = 0;
    vector<int> st;
    st.push_back(1);
    while (!st.empty()) {
        int u = st.back();
        if (itidx[u] == 0) tin[u] = timer++;
        if (itidx[u] < (int)child[u].size()) {
            st.push_back(child[u][itidx[u]++]);
        } else {
            tout[u] = timer - 1;
            st.pop_back();
        }
    }

    // Build trie of distinct patterns.
    vector<ACNode> trie(1);
    vector<vector<int>> patTins;
    for (int i = 1; i <= N; i++) {
        int v = 0;
        for (char ch : S[i]) {
            int c = ch - 'a';
            if (trie[v].next[c] == -1) {
                trie[v].next[c] = (int)trie.size();
                trie.emplace_back();
            }
            v = trie[v].next[c];
        }
        if (trie[v].out == -1) {
            trie[v].out = (int)patTins.size();
            patTins.push_back({});
        }
        patTins[trie[v].out].push_back(tin[i]);
    }
    for (auto& v : patTins) sort(v.begin(), v.end());

    // Build automaton (goto transitions), failure links, dictionary links.
    vector<int> dictLink(trie.size(), 0);
    queue<int> qq;
    for (int c = 0; c < 26; c++) {
        int v = trie[0].next[c];
        if (v == -1) trie[0].next[c] = 0;
        else {
            trie[v].link = 0;
            qq.push(v);
        }
    }
    while (!qq.empty()) {
        int v = qq.front();
        qq.pop();
        int link = trie[v].link;
        dictLink[v] = (trie[link].out != -1) ? link : dictLink[link];
        for (int c = 0; c < 26; c++) {
            int u = trie[v].next[c];
            if (u == -1) {
                trie[v].next[c] = trie[link].next[c];
            } else {
                trie[u].link = trie[link].next[c];
                qq.push(u);
            }
        }
    }

    vector<int> seen(patTins.size(), 0);
    int curMark = 1;
    vector<int> found;
    for (int j = 0; j < Q; j++) {
        found.clear();
        int v = 0;
        for (char ch : qt[j]) {
            v = trie[v].next[ch - 'a'];
            int w = (trie[v].out != -1) ? v : dictLink[v];
            while (w != 0) {
                int pid = trie[w].out;
                if (seen[pid] == curMark) break;
                seen[pid] = curMark;
                found.push_back(pid);
                w = dictLink[w];
            }
        }
        long long ans = 0;
        int L = tin[qx[j]], R = tout[qx[j]];
        for (int pid : found) {
            const auto& vec = patTins[pid];
            ans += upper_bound(vec.begin(), vec.end(), R) -
                   lower_bound(vec.begin(), vec.end(), L);
        }
        (*out) << ans << '\n';
        curMark++;
    }
    return 0;
}
