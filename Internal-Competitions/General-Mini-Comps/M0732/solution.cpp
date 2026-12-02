// M0732 Audiophobia
// For each query, find a path between two crossings minimising
// the loudest street on the path (the maximum edge weight).
// This bottleneck value is the same on every path inside a
// minimum spanning tree/forest, so all-pairs bottleneck values
// come from a Floyd-Warshall pass with min/max relaxation
// (C <= 100).  Unreachable pairs print "no path".
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int C, S, Q;
    if (!(cin >> C >> S >> Q)) return 0;
    const long long INF = (long long)4e18;
    vector<vector<long long>> d(C + 1, vector<long long>(C + 1, INF));
    for (int i = 1; i <= C; i++) d[i][i] = 0;
    for (int i = 0; i < S; i++) {
        int c1, c2;
        long long w;
        cin >> c1 >> c2 >> w;
        if (w < d[c1][c2]) d[c1][c2] = d[c2][c1] = w;
    }
    for (int k = 1; k <= C; k++)
        for (int i = 1; i <= C; i++) {
            if (d[i][k] == INF) continue;
            for (int j = 1; j <= C; j++) {
                long long nd = max(d[i][k], d[k][j]);
                if (nd < d[i][j]) d[i][j] = nd;
            }
        }
    string out;
    for (int i = 0; i < Q; i++) {
        int c1, c2;
        cin >> c1 >> c2;
        if (d[c1][c2] == INF) out += "no path\n";
        else {
            out += to_string(d[c1][c2]);
            out += '\n';
        }
    }
    cout << out;
    return 0;
}
