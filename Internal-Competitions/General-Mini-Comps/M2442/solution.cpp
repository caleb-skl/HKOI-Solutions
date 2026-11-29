#include <bits/stdc++.h>
using namespace std;

// M2442 Connecting the Lines. A rule (t, h, c, v) scores v for every
// starting cell whose h consecutive cells in direction t are all
// colour c. For a fixed direction and colour, the scoring runs are
// exactly the maximal blocks of consecutive painted cells of that
// colour along each line of that direction: a block of length len
// contributes F(len) = sum over rules v * max(0, len - h + 1), which
// is evaluated from the group's rules sorted by h with prefix sums.
// Painting one cell only changes the blocks through that cell on
// the four lines (one per direction), so each operation costs
// O(log) block surgery per direction plus O(log) F evaluations.

struct GroupInfo {
    vector<long long> hs;    // sorted rule lengths
    vector<long long> prefV; // prefix sums of v
    vector<long long> prefVH; // prefix sums of v*h
    long long F(long long len) const {
        if (hs.empty() || len < hs[0]) {
            // still need binary search for correctness when len < some h
        }
        int cnt = upper_bound(hs.begin(), hs.end(), len) - hs.begin();
        if (cnt == 0) return 0;
        return prefV[cnt - 1] * (len + 1) - prefVH[cnt - 1];
    }
};

struct Block { long long end; int colour; };
struct Line {
    map<long long, Block> blocks; // keyed by start coordinate u
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M;
    if (!(cin >> M)) return 0;
    struct Rule { int t; long long h; int c; long long v; };
    vector<Rule> rules(M);
    map<pair<int,int>, vector<pair<long long,long long>>> byGroup; // (t, c) -> list of (h, v)
    for (int i = 0; i < M; i++) {
        cin >> rules[i].t >> rules[i].h >> rules[i].c >> rules[i].v;
        byGroup[{rules[i].t, rules[i].c}].push_back({rules[i].h, rules[i].v});
    }
    unordered_map<long long, GroupInfo> groups;
    groups.reserve(byGroup.size() * 2);
    auto gkey = [&](int t, int c) { return ((long long)t << 32) | (unsigned int)c; };
    for (auto &kv : byGroup) {
        auto &vec = kv.second;
        sort(vec.begin(), vec.end());
        GroupInfo g;
        long long sv = 0, svh = 0;
        for (auto &hv : vec) {
            g.hs.push_back(hv.first);
            sv += hv.second; svh += hv.second * hv.first;
            g.prefV.push_back(sv); g.prefVH.push_back(svh);
        }
        groups[gkey(kv.first.first, kv.first.second)] = std::move(g);
    }
    auto groupF = [&](int t, int colour, long long len) -> long long {
        auto it = groups.find(gkey(t, colour));
        if (it == groups.end()) return 0;
        return it->second.F(len);
    };

    // direction data: for direction t, line key and coordinate u of cell (x, y)
    auto lineKeyU = [&](int t, long long x, long long y, long long &line, long long &u) {
        switch (t) {
            case 1: line = x; u = y; break;          // horizontal: row x, along y
            case 2: line = y; u = x; break;          // vertical: column y, along x
            case 3: line = x - y; u = x; break;      // diagonal
            default: line = x + y; u = x; break;     // antidiagonal
        }
    };
    array<unordered_map<long long, Line>, 5> lines;
    for (int t = 1; t <= 4; t++) lines[t].reserve(1024);
    unordered_map<long long, int> cellColour; // key = x<<32 | y
    auto ckey = [&](long long x, long long y) { return (x << 32) | (unsigned int)y; };

    long long total = 0;
    int N;
    cin >> N;
    for (int i = 0; i < N; i++) {
        long long x, y;
        int z;
        cin >> x >> y >> z;
        long long ck = ckey(x, y);
        auto cit = cellColour.find(ck);
        int old = (cit == cellColour.end()) ? 0 : cit->second;
        if (old != z) {
            for (int t = 1; t <= 4; t++) {
                long long lineId, u;
                lineKeyU(t, x, y, lineId, u);
                Line &ln = lines[t][lineId];
                auto &bm = ln.blocks;
                // remove old colour block containing u
                if (old != 0) {
                    auto it = bm.upper_bound(u);
                    if (it != bm.begin()) {
                        auto pit = prev(it);
                        long long st = pit->first;
                        long long en = pit->second.end;
                        int col = pit->second.colour;
                        if (col == old && st <= u && u <= en) {
                            total -= groupF(t, col, en - st + 1);
                            bm.erase(pit);
                            if (st <= u - 1) {
                                bm[st] = {u - 1, col};
                                total += groupF(t, col, (u - 1) - st + 1);
                            }
                            if (u + 1 <= en) {
                                bm[u + 1] = {en, col};
                                total += groupF(t, col, en - (u + 1) + 1);
                            }
                        }
                    }
                }
                // insert new colour at u, merging neighbours of colour z
                {
                    long long newL = u, newR = u;
                    auto itR = bm.find(u + 1);
                    if (itR != bm.end() && itR->second.colour == z) {
                        newR = itR->second.end;
                        total -= groupF(t, z, newR - (u + 1) + 1);
                        bm.erase(itR);
                    }
                    auto it = bm.upper_bound(u);
                    if (it != bm.begin()) {
                        auto pit = prev(it);
                        if (pit->second.end == u - 1 && pit->second.colour == z) {
                            newL = pit->first;
                            total -= groupF(t, z, (u - 1) - newL + 1);
                            bm.erase(pit);
                        }
                    }
                    bm[newL] = {newR, z};
                    total += groupF(t, z, newR - newL + 1);
                }
            }
            cellColour[ck] = z;
        }
        cout << total << "\n";
    }
    return 0;
}
