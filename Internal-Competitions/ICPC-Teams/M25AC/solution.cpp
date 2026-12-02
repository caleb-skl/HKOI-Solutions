// M25AC Lantern Riddle
// Characterisation (proved by case analysis on the six conditions
// and verified exhaustively on all strings over {a,b} of length
// <= 6 and {a,b,c} of length <= 4):
//   For X < Y < Z in lexicographic order, the six conditions
//   X'+Y' > Z' (all permutations) reduce to X+Y>Z, Y+X>Z, X+Z>Y,
//   and a triple is valid iff it is a proper prefix chain
//   X <| Y <| Z. Writing a = X, b = Y[|X|:], c = Z[|Y|:]:
//   let p = Y[:|b|] (the length-|b| prefix of Y = a+b).
//     p < b   -> invalid
//     p > b   -> valid iff c < a
//     p == b  -> valid iff c < min(a, e), e = Y[|b|:|Y|]
//   (The last two come from X+Y>Z and Y+X>Z once X+Z>Y is used to
//   force the chain; (3)-style condition X+Z>Y for the pair (X,Y)
//   is exactly p >= b and does not involve c.)
// Counting: build a trie of all strings. For each string Y (as the
// middle of the chain) and each string X that is a proper prefix
// of Y, test p >= b in O(1) with the Z-array of Y, then count the
// extensions Z of Y whose suffix c is lexicographically below the
// threshold T (a, or min(a,e)) by walking the trie from Y along T:
// children branching to a smaller character contribute their whole
// marked-subtree counts (prefix sums per node), and marked nodes
// on the T path itself are proper prefixes of T, hence < T.
#include <bits/stdc++.h>
using namespace std;

vector<int> zArray(const string &s) {
    int n = (int)s.size();
    vector<int> z(n, 0);
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }
    }
    z[0] = n;
    return z;
}

// compare s[x .. x+len) vs s[y .. y+len) using Z-array of s (lcp with prefix
// only works when x == 0; here both comparisons are against the prefix,
// i.e. x == 0). Returns -1, 0, 1.
int cmpPrefix(const string &s, const vector<int> &z, int y, int len) {
    int lcp = (y < (int)z.size()) ? z[y] : 0;
    if (lcp >= len) return 0;
    return (s[lcp] < s[y + lcp]) ? -1 : 1;
}

struct Trie {
    struct Node {
        int child[26];
        int parent = -1;
        int depth = 0;
        int strIdx = -1;      // >= 0 if a string ends here
        int sub = 0;          // marked nodes in subtree (including self)
        int pref[27];         // pref[k] = sum of sub over children with char < k
        Node() { memset(child, -1, sizeof(child)); memset(pref, 0, sizeof(pref)); }
    };
    vector<Node> t;
    Trie() { t.emplace_back(); }
    int insert(const string &s, int idx) {
        int v = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (t[v].child[c] == -1) {
                t[v].child[c] = (int)t.size();
                t.emplace_back();
                t.back().parent = v;
                t.back().depth = t[v].depth + 1;
            }
            v = t[v].child[c];
        }
        t[v].strIdx = idx;
        return v;
    }
    void buildSub() {
        for (int i = (int)t.size() - 1; i >= 0; i--) {
            int sum = (t[i].strIdx >= 0) ? 1 : 0;
            for (int c = 0; c < 26; c++) {
                int ch = t[i].child[c];
                if (ch != -1) sum += t[ch].sub;
            }
            t[i].sub = sum;
        }
        for (size_t i = 0; i < t.size(); i++) {
            int run = 0;
            for (int c = 0; c < 26; c++) {
                t[i].pref[c] = run;
                int ch = t[i].child[c];
                if (ch != -1) run += t[ch].sub;
            }
            t[i].pref[26] = run;
        }
    }
    // count marked descendants Z of node y (Z != y) whose path label
    // from y is < T = ts[toff .. toff+tlen)
    long long countLess(int y, const string &ts, int toff, int tlen) const {
        long long cnt = 0;
        int v = y;
        for (int pos = 0; pos < tlen; pos++) {
            int c = ts[toff + pos] - 'a';
            cnt += t[v].pref[c];
            v = t[v].child[c];
            if (v == -1) break;
            if (pos + 1 < tlen && t[v].strIdx >= 0) cnt += 1;  // proper prefix of T
        }
        return cnt;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> S(N);
    for (int i = 0; i < N; i++) cin >> S[i];

    Trie trie;
    vector<int> nodeOf(N);
    for (int i = 0; i < N; i++) nodeOf[i] = trie.insert(S[i], i);
    trie.buildSub();

    long long answer = 0;
    vector<int> ancestors;
    for (int yi = 0; yi < N; yi++) {
        const string &Y = S[yi];
        int yNode = nodeOf[yi];
        int ly = (int)Y.size();
        if (ly < 2) continue;  // need a proper prefix string and room for Z
        vector<int> z = zArray(Y);
        // marked proper ancestors X of Y
        ancestors.clear();
        for (int v = trie.t[yNode].parent; v > 0; v = trie.t[v].parent)
            if (trie.t[v].strIdx >= 0) ancestors.push_back(v);
        if (trie.t[0].strIdx >= 0) ancestors.push_back(0);  // empty string (not expected)
        for (int xNode : ancestors) {
            int lx = trie.t[xNode].depth;
            int lb = ly - lx;              // |b|
            // p vs b: compare Y[:|b|] with Y[lx : lx+lb)
            int cmp = cmpPrefix(Y, z, lx, lb);
            if (cmp < 0) continue;         // p < b: pair (X,Y) invalid
            if (cmp > 0) {
                // T = a = Y[:lx]
                answer += trie.countLess(yNode, Y, 0, lx);
            } else {
                // T = min(a, e); a = Y[:lx], e = Y[lb : lb+lx)
                int cmp2 = cmpPrefix(Y, z, lb, lx);
                if (cmp2 <= 0) answer += trie.countLess(yNode, Y, 0, lx);   // T = a
                else answer += trie.countLess(yNode, Y, lb, lx);            // T = e
            }
        }
    }
    cout << answer << "\n";
    return 0;
}
