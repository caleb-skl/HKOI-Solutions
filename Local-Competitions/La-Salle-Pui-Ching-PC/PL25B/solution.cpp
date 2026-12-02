#include <bits/stdc++.h>
using namespace std;

// PL25B Broken Joy-Con. Ben's walk is deterministic: from any cell
// he walks east to the first portal in his row (or to the finish
// on row R, or off the grid), teleports to its partner, and
// repeats. The state is the cell he is at after a teleport (or the
// start); at most 2K+1 states, so a repeated state means a loop.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long R, C;
    if (!(cin >> R >> C)) return 0;
    int K; cin >> K;
    struct Cell { long long r, c; int id; };
    vector<Cell> cells(2 * K);
    map<int, pair<long long,long long>> byId;
    map<pair<long long,long long>, int> idxOf;
    for (int i = 0; i < 2 * K; i++) {
        long long pr, pc; int id;
        cin >> pr >> pc >> id;
        cells[i] = {pr, pc, id};
        idxOf[{pr, pc}] = i;
    }
    for (auto &cl : cells) {
        if (byId.count(cl.id)) {
            auto other = byId[cl.id];
            // link both ways via partner index array below
            (void)other;
        } else byId[cl.id] = {cl.r, cl.c};
    }
    vector<int> partner(2 * K, -1);
    {
        map<int,int> firstSeen;
        for (int i = 0; i < 2 * K; i++) {
            int id = cells[i].id;
            if (firstSeen.count(id)) {
                int j = firstSeen[id];
                partner[i] = j; partner[j] = i;
            } else firstSeen[id] = i;
        }
    }
    // per-row sorted portal columns
    map<long long, vector<pair<long long,int>>> rows;
    for (int i = 0; i < 2 * K; i++) rows[cells[i].r].push_back({cells[i].c, i});
    for (auto &kv : rows) sort(kv.second.begin(), kv.second.end());

    auto nextPortal = [&](long long r, long long c) -> int {
        auto it = rows.find(r);
        if (it == rows.end()) return -1;
        auto &v = it->second;
        int lo = 0, hi = (int)v.size();
        while (lo < hi) { int mid = (lo + hi) / 2; if (v[mid].first <= c) lo = mid + 1; else hi = mid; }
        if (lo >= (int)v.size()) return -1;
        return v[lo].second;
    };

    // state: index into cells for a teleport-arrival, or -1 for start
    long long cr = 1, cc = 1;
    vector<char> seen(2 * K, 0);
    while (true) {
        if (cr == R && cc == C) { cout << "YES\n"; return 0; }
        int p = nextPortal(cr, cc);
        if (p == -1) {
            cout << (cr == R ? "YES\n" : "NO\n");
            return 0;
        }
        int q = partner[p];
        if (seen[q]) { cout << "NO\n"; return 0; }
        seen[q] = 1;
        cr = cells[q].r; cc = cells[q].c;
    }
}
