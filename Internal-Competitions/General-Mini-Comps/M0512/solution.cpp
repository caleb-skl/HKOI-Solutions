// M0512 Josephus II
// The father relation forms a tree; a man's "fons" are his
// tree neighbours.  A poor man is a remaining vertex of
// degree exactly 1 (a leaf of the remaining forest).  Each
// round the smallest-labelled poor man is eliminated by his
// only remaining neighbour; output the killers in order.
// A min-heap of poor men with lazy deletion gives
// O(N log N) for N <= 40000.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int A, B;
        cin >> A >> B;
        adj[A].push_back(B);
        adj[B].push_back(A);
    }
    vector<int> deg(N + 1);
    vector<char> alive(N + 1, 1);
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int v = 1; v <= N; v++) {
        deg[v] = (int)adj[v].size();
        if (deg[v] == 1) pq.push(v);
    }
    string out;
    int remaining = N;
    vector<int> nbr;
    while (remaining > 1) {
        int u = pq.top(); pq.pop();
        if (!alive[u] || deg[u] != 1) continue;
        int killer = -1;
        for (int w : adj[u]) if (alive[w]) killer = w;
        out += to_string(killer);
        out += '\n';
        alive[u] = 0;
        remaining--;
        deg[killer]--;
        if (deg[killer] == 1) pq.push(killer);
    }
    cout << out;
    return 0;
}
