#include <bits/stdc++.h>
using namespace std;

// M2551 Tree Programming (C++20 function task). The worked example on
// the task page defines the computation: after one iteration every
// node must hold 2 + (number of initially black neighbours), it must
// stay fixed under further iterations, and the answer is that count.
// update() sees only the node's own colour and its neighbours'
// colours, so: while the colour is still an initial colour (0 or 1),
// replace it by 2 + #{neighbours whose colour is 1}; once the colour
// is >= 2 it is final and is returned unchanged. answer() subtracts 2.
// (With S = 0 no update call ever happens and no answer() depending
// only on the node's own initial colour can produce the page's sample
// output - node 0 and node 3 share initial colour 1 but have different
// expected answers - so the S = 0 sample can only be illustrating the
// target values; see the README.)

int update(int my_colour, vector<int> neighbour_colours) {
    if (my_colour >= 2) return my_colour;
    int black = 0;
    for (int c : neighbour_colours) if (c == 1) black++;
    return 2 + black;
}

int answer(int my_colour) {
    if (my_colour >= 2) return my_colour - 2;
    return 0;
}

#ifdef LOCAL_TEST
// Mock grader mirroring the page's sample grader format: reads N S,
// the edges and the initial colours, runs S simultaneous iterations
// and prints the answers.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long S;
    if (!(cin >> N >> S)) return 0;
    vector<vector<int>> adj(N);
    for (int i = 0; i < N - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> col(N);
    for (int i = 0; i < N; i++) cin >> col[i];
    for (long long it = 0; it < S; it++) {
        vector<int> nxt(N);
        for (int v = 0; v < N; v++) {
            vector<int> nb;
            for (int w : adj[v]) nb.push_back(col[w]);
            sort(nb.begin(), nb.end());
            nxt[v] = update(col[v], nb);
        }
        col = nxt;
    }
    cout << "Output:";
    for (int v = 0; v < N; v++) cout << ' ' << answer(col[v]);
    cout << "\n";
    return 0;
}
#endif
