// M0533 Multiple
// Smallest positive multiple of N (N <= 100000) whose decimal
// digits all come from a given set: BFS over remainders mod
// N.  Starting from each allowed nonzero digit and appending
// digits in ascending order, BFS reaches remainder 0 with
// the fewest digits and, among those, the lexicographically
// (hence numerically) smallest string.  Parent pointers
// reconstruct the number, which can have up to N digits.
// If remainder 0 is unreachable, print 0.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N)) return 0;
    cin >> M;
    vector<int> digs;
    for (int i = 0; i < M; i++) {
        int x;
        cin >> x;
        digs.push_back(x);
    }
    sort(digs.begin(), digs.end());
    digs.erase(unique(digs.begin(), digs.end()), digs.end());
    vector<int> parent(N, -2); // -2 unvisited, -1 root
    vector<int> pd(N, -1);
    queue<int> q;
    for (int d : digs) {
        if (d == 0) continue;
        int r = d % N;
        if (parent[r] == -2) {
            parent[r] = -1;
            pd[r] = d;
            q.push(r);
        }
    }
    while (!q.empty() && parent[0] == -2) {
        int r = q.front(); q.pop();
        for (int d : digs) {
            int nr = (r * 10 + d) % N;
            if (parent[nr] == -2) {
                parent[nr] = r;
                pd[nr] = d;
                q.push(nr);
            }
        }
    }
    if (parent[0] == -2) {
        cout << 0 << "\n";
        return 0;
    }
    string ans;
    for (int r = 0; r != -1; r = parent[r]) ans.push_back(char('0' + pd[r]));
    reverse(ans.begin(), ans.end());
    cout << ans << "\n";
    return 0;
}
