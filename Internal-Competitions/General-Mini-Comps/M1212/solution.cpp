// M1212 Reunion
// Input order is K N M B: K people, N towns, M one-way bus lines,
// B = maximum number of buses.  Line 2 gives the K people's towns;
// each following line A B is a one-way bus line from A to B.
// A town is a reunion town if EVERY person can reach it taking at
// most B buses (zero buses allowed, so a person's own town counts
// for that person).  Print all reunion towns in ascending order,
// separated by a space.
//
// BFS from each distinct starting town, limited to depth B, with a
// per-source visited stamp; a town qualifies iff every source's
// BFS reached it.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int K, N, M, B;
    if (!(cin >> K >> N >> M >> B)) return 0;
    vector<int> people(K);
    for (int i = 0; i < K; i++) cin >> people[i];
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        if (1 <= a && a <= N && 1 <= b && b <= N) adj[a].push_back(b);
    }
    sort(people.begin(), people.end());
    people.erase(unique(people.begin(), people.end()), people.end());
    int S = (int)people.size();
    vector<int> cnt(N + 1, 0), seen(N + 1, 0), dist(N + 1, 0);
    vector<int> q;
    q.reserve(N);
    for (int si = 0; si < S; si++) {
        int s = people[si];
        int stamp = si + 1;
        q.clear();
        q.push_back(s);
        seen[s] = stamp;
        dist[s] = 0;
        cnt[s]++;
        size_t head = 0;
        while (head < q.size()) {
            int u = q[head++];
            if (dist[u] == B) continue;
            for (int v : adj[u]) {
                if (seen[v] != stamp) {
                    seen[v] = stamp;
                    dist[v] = dist[u] + 1;
                    cnt[v]++;
                    q.push_back(v);
                }
            }
        }
    }
    bool first = true;
    for (int v = 1; v <= N; v++) {
        if (cnt[v] == S) {
            if (!first) cout << ' ';
            cout << v;
            first = false;
        }
    }
    cout << "\n";
    return 0;
}
