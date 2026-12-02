// M1903 Zero and Love Locks
// Locks form a rooted tree; a round naming password U
// removes every still-present lock with password U plus
// its whole subtree.  Passwords have only 1000 possible
// values, and after the first round naming U no lock with
// password U remains, so each password is processed at
// most once.  An Euler tour plus a DSU "next alive
// position" scan removes each lock exactly once overall.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> pw(N + 1);
    vector<vector<int>> children(N + 1);
    string s;
    cin >> s;
    pw[1] = stoi(s);
    for (int i = 2; i <= N; i++) {
        int L;
        cin >> s >> L;
        pw[i] = stoi(s);
        children[L].push_back(i);
    }
    // Euler tour (iterative)
    vector<int> tin(N + 1), tout(N + 1), euler(N);
    int timer = 0;
    vector<pair<int, int>> stack = {{1, 0}};
    while (!stack.empty()) {
        auto [u, idx] = stack.back();
        stack.pop_back();
        if (idx == 0) {
            tin[u] = timer;
            euler[timer] = u;
            timer++;
            stack.push_back({u, 1});
            for (int i = (int)children[u].size() - 1; i >= 0; i--)
                stack.push_back({children[u][i], 0});
        } else {
            tout[u] = timer;
        }
    }
    vector<vector<int>> byPw(1000);
    for (int i = 1; i <= N; i++) byPw[pw[i]].push_back(i);
    // DSU next-alive over Euler positions
    vector<int> nxt(N + 1);
    iota(nxt.begin(), nxt.end(), 0);
    auto find = [&](int x) {
        int root = x;
        while (root < N && nxt[root] != root) root = nxt[root];
        while (x < N && nxt[x] != root) { int t = nxt[x]; nxt[x] = root; x = t; }
        return root;
    };
    vector<char> alive(N + 1, 1);
    vector<char> pwDone(1000, 0);
    int Q;
    cin >> Q;
    string out;
    for (int i = 0; i < Q; i++) {
        cin >> s;
        int u = stoi(s);
        long long removed = 0;
        if (!pwDone[u]) {
            pwDone[u] = 1;
            for (int v : byPw[u]) {
                if (!alive[v]) continue;
                int p = find(tin[v]);
                while (p < tout[v]) {
                    alive[euler[p]] = 0;
                    nxt[p] = p + 1;
                    removed++;
                    p = find(p); // next alive position
                }
            }
        }
        out += to_string(removed);
        out += '\n';
    }
    cout << out;
    return 0;
}
