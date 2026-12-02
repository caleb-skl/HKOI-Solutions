// M1762 Ugly Strings
// Count substrings of S that contain none of the given patterns.
// Aho-Corasick over S: for each right end r, let A_r be the
// largest starting position of any pattern occurrence ending at
// or before r (from the shortest pattern ending at each
// position).  Substrings ending at r are bad iff they start at
// or before A_r, so the number of good ones is r - A_r.
#include <bits/stdc++.h>
using namespace std;

int main() {
    if (!freopen("ugly.in", "r", stdin)) return 0;
    freopen("ugly.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int L;
    if (!(cin >> L)) return 0;
    string S;
    cin >> S;
    int M;
    cin >> M;
    struct Node {
        int next[26];
        int link;
        int minOut; // shortest pattern length ending here (via links)
        Node() {
            memset(next, -1, sizeof(next));
            link = 0;
            minOut = INT_MAX;
        }
    };
    vector<Node> trie(1);
    string pat;
    for (int i = 0; i < M; i++) {
        cin >> pat;
        int v = 0;
        for (char ch : pat) {
            int c = ch - 'a';
            if (trie[v].next[c] == -1) {
                trie[v].next[c] = (int)trie.size();
                trie.push_back(Node());
            }
            v = trie[v].next[c];
        }
        trie[v].minOut = min(trie[v].minOut, (int)pat.size());
    }
    // build automaton
    queue<int> q;
    for (int c = 0; c < 26; c++) {
        int u = trie[0].next[c];
        if (u != -1) {
            trie[u].link = 0;
            q.push(u);
        } else {
            trie[0].next[c] = 0;
        }
    }
    while (!q.empty()) {
        int v = q.front(); q.pop();
        trie[v].minOut = min(trie[v].minOut, trie[trie[v].link].minOut);
        for (int c = 0; c < 26; c++) {
            int u = trie[v].next[c];
            if (u != -1) {
                trie[u].link = trie[trie[v].link].next[c];
                q.push(u);
            } else {
                trie[v].next[c] = trie[trie[v].link].next[c];
            }
        }
    }
    long long ans = 0;
    long long A = -1; // A_r
    int state = 0;
    for (int r = 0; r < (int)S.size(); r++) {
        state = trie[state].next[S[r] - 'a'];
        if (trie[state].minOut != INT_MAX) {
            long long start = (long long)r - trie[state].minOut + 1;
            if (start > A) A = start;
        }
        ans += (long long)r - A;
    }
    cout << ans << "\n";
    return 0;
}
