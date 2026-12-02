// M1952 Rap in HKOI
// Dynamic set of points (r, b) with weights f under Manhattan distance.
// With u = r + b, v = r - b we have |dr| + |db| = max(|du|, |dv|), so:
//  - type 3 (sum of f within distance d) is a weighted axis-aligned square
//    sum in (u, v) space -> offline CDQ divide & conquer over time with a
//    Fenwick tree over compressed v, O(log^2 Q) per operation;
//  - type 4 (farthest distance) only needs the extreme u and v values in
//    the live set -> two Fenwick count trees over the compressed
//    coordinates of all inserted points.
// The parser accepts both statement versions of the type-2 event
// ("2 r b f" and "2 r b"); the stored f is used either way.
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> bit;
    Fenwick(int n = 0) { init(n); }
    void init(int n_) { n = n_; bit.assign(n + 1, 0); }
    void add(int idx, long long delta) { // 0-based
        for (int i = idx + 1; i <= n; i += i & -i) bit[i] += delta;
    }
    long long sumPrefix(int idx) const { // sum over [0..idx], idx may be -1
        long long s = 0;
        for (int i = idx + 1; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    int kth(long long k) const { // smallest idx with prefix sum > k (k < total)
        int idx = 0;
        int pw = 1;
        while ((pw << 1) <= n) pw <<= 1;
        for (int step = pw; step; step >>= 1) {
            int nxt = idx + step;
            if (nxt <= n && bit[nxt] <= k) { k -= bit[nxt]; idx = nxt; }
        }
        return idx; // 0-based position = idx (since internal idx is 1-based count)
    }
};

// ---- CDQ for type-3 queries ----
struct Item {
    int time;          // event index
    long long u;       // update: point u; query part: U bound
    long long v;       // update: point v; query part: V bound
    long long w;       // update weight (+f / -f)
    int qid;           // query part: answer slot
    int sign;          // query part: +1 / -1
    bool isQuery;
};
static vector<Item> a, tmp;
static Fenwick bitV;
static vector<long long> allV; // compressed v of updates
static vector<long long> answers3;

static void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    // Both halves are now sorted by u (the recursion's merge step leaves
    // them so), and each half still holds exactly its original time range.
    // Merge step: left-half updates contribute to right-half query parts.
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i].u <= a[j].u) {
            if (!a[i].isQuery) {
                int vi = lower_bound(allV.begin(), allV.end(), a[i].v) - allV.begin();
                bitV.add(vi, a[i].w);
            }
            tmp[k++] = a[i++];
        } else {
            if (a[j].isQuery) {
                int vi = int(upper_bound(allV.begin(), allV.end(), a[j].v) - allV.begin()) - 1;
                if (vi >= 0) answers3[a[j].qid] += (long long)a[j].sign * bitV.sumPrefix(vi);
            }
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) {
        if (!a[i].isQuery) {
            int vi = lower_bound(allV.begin(), allV.end(), a[i].v) - allV.begin();
            bitV.add(vi, a[i].w);
        }
        tmp[k++] = a[i++];
    }
    while (j <= r) {
        if (a[j].isQuery) {
            int vi = int(upper_bound(allV.begin(), allV.end(), a[j].v) - allV.begin()) - 1;
            if (vi >= 0) answers3[a[j].qid] += (long long)a[j].sign * bitV.sumPrefix(vi);
        }
        tmp[k++] = a[j++];
    }
    for (int t = l; t <= mid; t++)
        if (!a[t].isQuery) {
            int vi = lower_bound(allV.begin(), allV.end(), a[t].v) - allV.begin();
            bitV.add(vi, -a[t].w);
        }
    for (int t = l; t <= r; t++) a[t] = tmp[t];
}

struct Event {
    int type;
    long long r, b, x; // x = f (type 1) or d (type 3)
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("rap.in", "r", stdin)) return 0;
    if (!freopen("rap.out", "w", stdout)) return 0;
    int Q;
    if (!(cin >> Q)) return 0;
    string line;
    getline(cin, line);
    vector<Event> ev;
    ev.reserve(Q);
    vector<long long> us, vs;
    for (int i = 0; i < Q; i++) {
        getline(cin, line);
        if (line.empty()) { i--; continue; }
        stringstream ss(line);
        Event e{};
        ss >> e.type >> e.r >> e.b;
        if (e.type == 1 || e.type == 3) ss >> e.x;
        // type 2 may carry a trailing f in one statement version; ignored.
        ev.push_back(e);
        if (e.type == 1) {
            us.push_back(e.r + e.b);
            vs.push_back(e.r - e.b);
        }
    }
    sort(us.begin(), us.end());
    us.erase(unique(us.begin(), us.end()), us.end());
    sort(vs.begin(), vs.end());
    vs.erase(unique(vs.begin(), vs.end()), vs.end());
    Fenwick cntU((int)us.size()), cntV((int)vs.size());
    allV = vs;

    struct LiveInfo { long long u, v, f; };
    unordered_map<long long, LiveInfo> live;
    live.reserve(Q * 2);
    auto key = [](long long r, long long b) {
        return ((r + 2000000005LL) << 32) | (unsigned int)(b + 2000000005LL);
    };

    vector<Item> items;
    items.reserve(Q * 2);
    vector<long long> outAns;      // answers in output order (type 3 and 4)
    vector<int> outKind;           // 3 or 4
    vector<int> outSlot;           // for type 3: index into answers3
    int q3 = 0;
    long long liveCnt = 0;
    for (int i = 0; i < Q; i++) {
        const Event& e = ev[i];
        long long u = e.r + e.b, v = e.r - e.b;
        if (e.type == 1) {
            live[key(e.r, e.b)] = {u, v, e.x};
            cntU.add(lower_bound(us.begin(), us.end(), u) - us.begin(), 1);
            cntV.add(lower_bound(vs.begin(), vs.end(), v) - vs.begin(), 1);
            liveCnt++;
            items.push_back({i, u, v, e.x, -1, 0, false});
        } else if (e.type == 2) {
            auto it = live.find(key(e.r, e.b));
            LiveInfo li = it->second;
            live.erase(it);
            cntU.add(lower_bound(us.begin(), us.end(), li.u) - us.begin(), -1);
            cntV.add(lower_bound(vs.begin(), vs.end(), li.v) - vs.begin(), -1);
            liveCnt--;
            items.push_back({i, li.u, li.v, -li.f, -1, 0, false});
        } else if (e.type == 3) {
            long long d = e.x;
            int id = q3++;
            // F(U, V) prefix parts
            items.push_back({i, u + d, v + d, 0, id, +1, true});
            items.push_back({i, u - d - 1, v + d, 0, id, -1, true});
            items.push_back({i, u + d, v - d - 1, 0, id, -1, true});
            items.push_back({i, u - d - 1, v - d - 1, 0, id, +1, true});
            outKind.push_back(3);
            outSlot.push_back(id);
            outAns.push_back(0);
        } else if (e.type == 4) {
            int ui0 = cntU.kth(0);
            int ui1 = cntU.kth(liveCnt - 1);
            int vi0 = cntV.kth(0);
            int vi1 = cntV.kth(liveCnt - 1);
            long long best = 0;
            best = max(best, llabs(u - us[ui0]));
            best = max(best, llabs(u - us[ui1]));
            best = max(best, llabs(v - vs[vi0]));
            best = max(best, llabs(v - vs[vi1]));
            outKind.push_back(4);
            outSlot.push_back(-1);
            outAns.push_back(best);
        }
    }
    answers3.assign(q3, 0);
    a = items;
    // CDQ works on time order; items were pushed in time order already, but
    // the merge step reorders by u within the recursion, so sort a copy by
    // time first (stable) — `items` is already time-ordered.
    tmp.resize(a.size());
    bitV.init((int)allV.size());
    if (!a.empty()) cdq(0, (int)a.size() - 1);
    for (size_t i = 0; i < outAns.size(); i++)
        if (outKind[i] == 3) outAns[i] = answers3[outSlot[i]];
    for (long long x : outAns) cout << x << '\n';
    return 0;
}
