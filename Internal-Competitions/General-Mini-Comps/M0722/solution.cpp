// M0722 Nations
// Cities are created one by one (NEW, with flight costs to all
// existing cities), nations merge (MERGE), and QUERY asks the
// cheapest travel cost between two cities, where travel inside
// a nation is free.  Nations (at most 100 at any time) are the
// real graph nodes: the cost between nations is the shortest
// flight path.  An all-pairs distance matrix over nations is
// maintained incrementally: inserting a nation costs one
// min-plus pass plus a relaxation through the new node, and
// merging two nations takes the element-wise minimum of their
// rows followed by a relaxation through the merged node --
// O(nations^2) per operation.  A disjoint-set union tracks
// which nation each city belongs to.
#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R;
    if (!(cin >> R)) return 0;
    vector<vector<int>> dist(R + 5, vector<int>(R + 5, INF));
    vector<char> live(R + 5, 0);
    vector<int> parent(1, 0);      // DSU over cities, 1-based (slot 0 unused)
    vector<int> compNation(1, -1); // nation id per city (valid at DSU roots)
    int cities = 0, nations = 0;
    function<int(int)> find = [&](int x) {
        int r = x;
        while (parent[r] != r) r = parent[r];
        while (parent[x] != r) { int n = parent[x]; parent[x] = r; x = n; }
        return r;
    };
    vector<int> liveIds;
    auto collectLive = [&]() {
        liveIds.clear();
        for (int i = 1; i <= nations; i++) if (live[i]) liveIds.push_back(i);
    };
    // relax all pairs through nation w (its row/column already final)
    auto relaxThrough = [&](int w) {
        for (int x : liveIds) {
            if (dist[x][w] == INF) continue;
            for (int y : liveIds) {
                if (dist[w][y] == INF) continue;
                if (dist[x][y] > dist[x][w] + dist[w][y])
                    dist[x][y] = dist[x][w] + dist[w][y];
            }
        }
    };
    string out;
    for (int op = 0; op < R; op++) {
        string cmd;
        cin >> cmd;
        if (cmd == "NEW") {
            vector<int> c(cities + 1);
            for (int i = 1; i <= cities; i++) cin >> c[i];
            cities++;
            parent.push_back(cities);
            compNation.push_back(-1);
            int nid = ++nations;
            compNation[cities] = nid;
            live[nid] = 1;
            // direct cost from the new nation to each existing nation
            vector<int> d(nations + 1, INF);
            for (int i = 1; i < cities; i++) {
                int g = compNation[find(i)];
                d[g] = min(d[g], c[i]);
            }
            collectLive();
            for (int x : liveIds) {
                int bestv = d[x];
                for (int y : liveIds) {
                    if (y == nid) continue;
                    if (d[y] != INF && dist[y][x] != INF)
                        bestv = min(bestv, d[y] + dist[y][x]);
                }
                dist[nid][x] = dist[x][nid] = bestv;
            }
            dist[nid][nid] = 0;
            relaxThrough(nid);
        } else if (cmd == "MERGE") {
            int x, y;
            cin >> x >> y;
            int rx = find(x), ry = find(y);
            if (rx != ry) {
                int A = compNation[rx], B = compNation[ry];
                collectLive();
                for (int z : liveIds) {
                    int nd = min(dist[A][z], dist[B][z]);
                    dist[A][z] = dist[z][A] = nd;
                }
                dist[A][A] = 0;
                live[B] = 0;
                parent[ry] = rx;
                compNation[rx] = A;
                collectLive();
                relaxThrough(A);
            }
        } else if (cmd == "QUERY") {
            int x, y;
            cin >> x >> y;
            int rx = find(x), ry = find(y);
            int ans = 0;
            if (rx != ry) ans = dist[compNation[rx]][compNation[ry]];
            out += to_string(ans);
            out += '\n';
        }
    }
    cout << out;
    return 0;
}
