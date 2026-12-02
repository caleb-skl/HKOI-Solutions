// M2203 Assemble
// Maximise (group size) x (length of longest common
// prefix).  In a trie of all strings, the group of strings
// sharing a prefix of length d is exactly the subtree of
// the depth-d node for that prefix, with size = the node's
// pass count; the best group is the node maximising
// count * depth (depth-S nodes cover singleton groups).
// Output every input string having the best prefix.
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int child[26];
    int cnt = 0;
    Node() { memset(child, -1, sizeof child); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, S;
    if (!(cin >> N >> S)) return 0;
    vector<string> ws(N);
    for (auto& w : ws) cin >> w;
    vector<Node> trie(1);
    for (auto& w : ws) {
        int u = 0;
        trie[u].cnt++;
        for (char ch : w) {
            int c = ch - 'A';
            if (trie[u].child[c] < 0) {
                trie[u].child[c] = (int)trie.size();
                trie.emplace_back();
            }
            u = trie[u].child[c];
            trie[u].cnt++;
        }
    }
    long long best = -1;
    string bestPrefix;
    // DFS carrying the prefix
    vector<pair<int, string>> stack = {{0, ""}};
    while (!stack.empty()) {
        auto [u, pref] = stack.back();
        stack.pop_back();
        long long score = (long long)trie[u].cnt * (long long)pref.size();
        if (score > best) { best = score; bestPrefix = pref; }
        for (int c = 0; c < 26; c++) {
            int v = trie[u].child[c];
            if (v >= 0) stack.push_back({v, pref + char('A' + c)});
        }
    }
    vector<string> group;
    for (auto& w : ws)
        if (w.compare(0, bestPrefix.size(), bestPrefix) == 0) group.push_back(w);
    cout << group.size() << "\n";
    for (auto& w : group) cout << w << "\n";
    return 0;
}
