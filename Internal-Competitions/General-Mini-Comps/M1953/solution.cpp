// M1953 Sightseeing Trail (statement version C — interval quests)
// Query(l, r) = (sum of distinct a-values in a[l..r]) + (sum of v over
// active quests (lq, rq, v) with [lq, rq] inside [l, r]).
// Both parts are offline dynamic 2D prefix sums, solved by one CDQ
// divide & conquer over time:
//  - Distinct values: position i contributes a_i iff prev[i] < l <= i <= r,
//    where prev[i] is the previous occurrence of the same value.  A point
//    update rewrites O(1) (position, prev) points (its own entry and the
//    entries of its old/new successors), tracked with per-value ordered
//    sets of positions.
//  - Quests: point (lq, rq) carries weight +-v; the query is the rectangle
//    lq >= l, rq <= r = H(N, r) - H(l-1, r).
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> bit;
    Fenwick(int n = 0) { init(n); }
    void init(int n_) { n = n_; bit.assign(n + 1, 0); }
    void add(int idx, long long delta) { // 1-based
        for (int i = idx; i <= n; i += i & -i) bit[i] += delta;
    }
    long long sumPrefix(int idx) const {
        long long s = 0;
        for (int i = idx; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
};

struct Item {
    int x;         // sort key for the merge (position / quest l)
    int y;         // BIT index (1-based)
    long long w;   // update weight
    int qid;       // query part: answer slot
    int sign;      // query part: +1 / -1
    bool isQuery;
};
static vector<Item> a, tmp;
static Fenwick bit;
static vector<long long> ansArr;

static void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i].x <= a[j].x) {
            if (!a[i].isQuery) bit.add(a[i].y, a[i].w);
            tmp[k++] = a[i++];
        } else {
            if (a[j].isQuery) ansArr[a[j].qid] += (long long)a[j].sign * bit.sumPrefix(a[j].y);
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) {
        if (!a[i].isQuery) bit.add(a[i].y, a[i].w);
        tmp[k++] = a[i++];
    }
    while (j <= r) {
        if (a[j].isQuery) ansArr[a[j].qid] += (long long)a[j].sign * bit.sumPrefix(a[j].y);
        tmp[k++] = a[j++];
    }
    for (int t = l; t <= mid; t++)
        if (!a[t].isQuery) bit.add(a[t].y, -a[t].w);
    for (int t = l; t <= r; t++) a[t] = tmp[t];
}

static vector<long long> solveCDQ(vector<Item> items, int bitSize, int nq) {
    ansArr.assign(nq, 0);
    a = move(items);
    tmp.resize(a.size());
    bit.init(bitSize);
    if (!a.empty()) cdq(0, (int)a.size() - 1);
    return ansArr;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("trail.in", "r", stdin)) return 0;
    if (!freopen("trail.out", "w", stdout)) return 0;
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<long long> curA(N + 1);
    for (int i = 1; i <= N; i++) cin >> curA[i];

    struct Op { int t; long long x, y, z; };
    vector<Op> ops(Q);
    for (int i = 0; i < Q; i++) {
        cin >> ops[i].t;
        if (ops[i].t == 1 || ops[i].t == 2) cin >> ops[i].x >> ops[i].y >> ops[i].z;
        else cin >> ops[i].x >> ops[i].y;
    }
    int nq = 0;
    for (auto& op : ops) if (op.t == 4) nq++;
    vector<long long> ansDistinct(nq, 0), ansQuest(nq, 0);

    // ---- Part 1: distinct-value sums ----
    {
        vector<Item> items;
        items.reserve(N + 6 * Q);
        unordered_map<long long, set<int>> posOf;
        posOf.reserve(N * 2);
        for (int i = 1; i <= N; i++) posOf[curA[i]].insert(i);
        vector<int> prevInit(N + 1, 0);
        for (auto& kv : posOf) {
            int p = 0;
            for (int idx : kv.second) { prevInit[idx] = p; p = idx; }
        }
        for (int i = 1; i <= N; i++)
            items.push_back({i, prevInit[i] + 1, curA[i], -1, 0, false});
        int qid = -1;
        for (int t = 0; t < Q; t++) {
            const Op& op = ops[t];
            if (op.t == 3) {
                int x = (int)op.x;
                long long nw = op.y, old = curA[x];
                if (nw == old) continue;
                auto& setOld = posOf[old];
                auto itx = setOld.find(x);
                int prevX = (itx == setOld.begin()) ? 0 : *prev(itx);
                auto itn = next(itx);
                int succOld = (itn == setOld.end()) ? 0 : *itn;
                items.push_back({x, prevX + 1, -old, -1, 0, false});
                if (succOld) {
                    items.push_back({succOld, x + 1, -old, -1, 0, false});
                    items.push_back({succOld, prevX + 1, old, -1, 0, false});
                }
                setOld.erase(itx);
                auto& setNew = posOf[nw];
                auto itlow = setNew.lower_bound(x);
                int succNew = (itlow == setNew.end()) ? 0 : *itlow;
                int predNew = (itlow == setNew.begin()) ? 0 : *prev(itlow);
                items.push_back({x, predNew + 1, nw, -1, 0, false});
                if (succNew) {
                    items.push_back({succNew, predNew + 1, -nw, -1, 0, false});
                    items.push_back({succNew, x + 1, nw, -1, 0, false});
                }
                setNew.insert(x);
                curA[x] = nw;
            } else if (op.t == 4) {
                qid++;
                int l = (int)op.x, r = (int)op.y;
                // G(r, l-1) - G(l-1, l-1); BIT index of bound P is P + 1
                items.push_back({r, l, 0, qid, +1, true});
                items.push_back({l - 1, l, 0, qid, -1, true});
            }
        }
        ansDistinct = solveCDQ(move(items), N + 2, nq);
    }
    // ---- Part 2: quest interval sums ----
    {
        vector<Item> items;
        items.reserve(3 * Q);
        int qid = -1;
        for (int t = 0; t < Q; t++) {
            const Op& op = ops[t];
            if (op.t == 1) items.push_back({(int)op.x, (int)op.y, op.z, -1, 0, false});
            else if (op.t == 2) items.push_back({(int)op.x, (int)op.y, -op.z, -1, 0, false});
            else if (op.t == 4) {
                qid++;
                int l = (int)op.x, r = (int)op.y;
                items.push_back({N, r, 0, qid, +1, true});
                items.push_back({l - 1, r, 0, qid, -1, true});
            }
        }
        ansQuest = solveCDQ(move(items), N + 2, nq);
    }
    for (int i = 0; i < nq; i++) cout << ansDistinct[i] + ansQuest[i] << '\n';
    return 0;
}
