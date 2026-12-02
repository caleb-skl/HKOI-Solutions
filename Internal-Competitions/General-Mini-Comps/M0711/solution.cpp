// M0711 Street Fighter
// Scan the log; a move is made whenever a motion ends at the
// current position.  A motion is some direction characters
// (^ v < >) followed by exactly one attack (p or k), so every
// occurrence ends at an attack character and contains no other
// attack character: two occurrences can therefore only nest at
// a shared end position, never partially overlap.  At each end
// position the statement's tie-break ("the move whose motion
// first occurred") is the earliest start, i.e. the longest
// motion ending there.  Aho-Corasick over the motions finds,
// for each position, the longest motion ending there.
#include <bits/stdc++.h>
using namespace std;

static int cidx(char c) {
    switch (c) {
        case '^': return 0;
        case 'v': return 1;
        case '<': return 2;
        case '>': return 3;
        case 'p': return 4;
        case 'k': return 5;
    }
    return -1;
}

struct Node {
    int next[6];
    int link;
    int outLen;   // longest motion ending in this state (0 = none)
    int outMove;  // which move it belongs to
    Node() : link(0), outLen(0), outMove(-1) {
        memset(next, -1, sizeof next);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string line;
    getline(cin, line);
    vector<string> names(N);
    vector<Node> trie(1);
    for (int i = 0; i < N; i++) {
        getline(cin, names[i]);
        string motion;
        getline(cin, motion);
        int v = 0;
        bool ok = true;
        for (char c : motion) {
            int k = cidx(c);
            if (k < 0) { ok = false; break; }
            if (trie[v].next[k] == -1) {
                trie[v].next[k] = (int)trie.size();
                trie.emplace_back();
            }
            v = trie[v].next[k];
        }
        // identical motions: the first defined move wins
        if (ok && trie[v].outMove == -1) {
            trie[v].outLen = (int)motion.size();
            trie[v].outMove = i;
        }
    }
    string log;
    getline(cin, log);
    // build failure links and propagate longest outputs
    queue<int> q;
    for (int k = 0; k < 6; k++) {
        int v = trie[0].next[k];
        if (v != -1) {
            trie[v].link = 0;
            q.push(v);
        } else {
            trie[0].next[k] = 0;
        }
    }
    while (!q.empty()) {
        int v = q.front(); q.pop();
        int link = trie[v].link;
        if (trie[link].outLen > trie[v].outLen) {
            trie[v].outLen = trie[link].outLen;
            trie[v].outMove = trie[link].outMove;
        }
        for (int k = 0; k < 6; k++) {
            int u = trie[v].next[k];
            if (u != -1) {
                trie[u].link = trie[link].next[k];
                q.push(u);
            } else {
                trie[v].next[k] = trie[link].next[k];
            }
        }
    }
    string out;
    int state = 0;
    for (char c : log) {
        int k = cidx(c);
        if (k < 0) { state = 0; continue; }
        state = trie[state].next[k];
        if (trie[state].outMove != -1) {
            out += names[trie[state].outMove];
            out += '\n';
        }
    }
    cout << out;
    return 0;
}
