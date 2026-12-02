// M1862 Little Patterns, Big Canvas
// Painting two cells per second with no shared row or column means
// the 1-cells (edges of the bipartite graph between rows and
// columns) must be partitioned into groups of size at most 2, each
// group a matching.  The minimum number of seconds is therefore
// max(ceil(M/2), max row sum): the first bound because at most two
// cells are painted per second, the second because the cells of one
// row need distinct seconds; and the pairing achieving it always
// exists for bipartite graphs (an intersecting family of edges in a
// bipartite graph is a star, so the row bound is the only
// obstruction beyond the count bound).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    long long M = 0;
    long long mx = 0;
    string line;
    for (int i = 0; i < n; i++) {
        cin >> line;
        long long cnt = 0;
        for (char ch : line) if (ch == '1') cnt++;
        M += cnt;
        mx = max(mx, cnt);
    }
    cout << max((M + 1) / 2, mx) << "\n";
    return 0;
}
