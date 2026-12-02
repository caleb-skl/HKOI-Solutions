#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n = 0) { init(n); }
    void init(int n_) { n = n_; bit.assign(n + 1, 0); }
    void add(int idx, int delta) { // 0-based
        for (int i = idx + 1; i <= n; i += i & -i) bit[i] += delta;
    }
    int sumPrefix(int idx) const { // sum over [0..idx], idx may be -1
        int s = 0;
        for (int i = idx + 1; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    int total() const { return sumPrefix(n - 1); }
    int kth(int k) const { // smallest idx with prefix >= k (k >= 1)
        int idx = 0, mask = 1;
        while ((mask << 1) <= n) mask <<= 1;
        for (int d = mask; d; d >>= 1) {
            int nxt = idx + d;
            if (nxt <= n && bit[nxt] < k) {
                idx = nxt;
                k -= bit[nxt];
            }
        }
        return idx; // 0-based slot = idx (since idx is count of elements before)
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("walk.in", "r", stdin)) return 0;
    if (!freopen("walk.out", "w", stdout)) return 0;
    int n, m;
    long long L;
    if (!(cin >> n >> m >> L)) return 0;
    vector<long long> pos(m, 0);
    for (int i = 1; i < m; i++) {
        long long a;
        cin >> a;
        pos[i] = pos[i - 1] + a;
    }
    vector<int> capIn(m);
    for (int i = 0; i < m; i++) cin >> capIn[i];
    vector<int> s(n);
    vector<long long> b(n);
    for (int i = 0; i < n; i++) cin >> s[i] >> b[i];

    // exits with capacity, in position order
    vector<long long> epos;
    vector<int> eidx, ecap;
    for (int i = 0; i < m; i++)
        if (capIn[i] > 0) {
            epos.push_back(pos[i]);
            eidx.push_back(i);
            ecap.push_back(capIn[i]);
        }
    int mm = (int)epos.size();
    vector<long long> k(n, 0);
    if (mm == 0) {
        cout << 0 << "\n";
        return 0;
    }
    Fenwick ft(mm);
    for (int i = 0; i < mm; i++) ft.add(i, 1);

    using Ev = tuple<long long, int>; // (time, person)
    priority_queue<Ev, vector<Ev>, greater<Ev>> pq;
    vector<int> slot(n, -1);
    vector<char> done(n, 0);
    for (int i = 0; i < n; i++) {
        int sl;
        long long d;
        if (s[i] == 0) {
            sl = lower_bound(epos.begin(), epos.end(), b[i]) - epos.begin();
            if (sl == mm) sl = 0;
            d = (epos[sl] - b[i] + L) % L;
        } else {
            sl = upper_bound(epos.begin(), epos.end(), b[i]) - epos.begin() - 1;
            if (sl < 0) sl = mm - 1;
            d = (b[i] - epos[sl] + L) % L;
        }
        slot[i] = sl;
        pq.emplace(d, i);
    }
    auto next_ccw = [&](int sl) {
        int cntLe = ft.sumPrefix(sl);
        if (ft.total() - cntLe > 0) return ft.kth(cntLe + 1);
        return ft.kth(1);
    };
    auto prev_cw = [&](int sl) {
        int cntLt = ft.sumPrefix(sl - 1);
        if (cntLt > 0) return ft.kth(cntLt);
        return ft.kth(ft.total());
    };
    while (!pq.empty()) {
        auto [t, i] = pq.top();
        pq.pop();
        if (done[i]) continue;
        int sl = slot[i];
        if (ecap[sl] > 0) {
            k[i] = eidx[sl] + 1;
            done[i] = 1;
            if (--ecap[sl] == 0) ft.add(sl, -1);
            continue;
        }
        if (ft.total() == 0) {
            done[i] = 1;
            continue;
        }
        int ne;
        long long d;
        if (s[i] == 0) {
            ne = next_ccw(sl);
            d = (epos[ne] - epos[sl] + L) % L;
        } else {
            ne = prev_cw(sl);
            d = (epos[sl] - epos[ne] + L) % L;
        }
        slot[i] = ne;
        pq.emplace(t + d, i);
    }
    long long ans = 0;
    for (int i = 0; i < n; i++) ans ^= (long long)(i + 1) * k[i];
    cout << ans << "\n";
    return 0;
}
