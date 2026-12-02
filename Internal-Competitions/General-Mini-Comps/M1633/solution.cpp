// M1633 Area of Rectangles
// Union area of axis-aligned rectangles: sweep line over x with a
// coordinate-compressed y axis and a segment tree storing cover counts
// and covered lengths.
#include <bits/stdc++.h>
using namespace std;

struct Event {
    long long x, y1, y2;
    int delta;
    bool operator<(Event const& o) const { return x < o.x; }
};

vector<long long> ys;
vector<int> cnt;
vector<long long> len;

void pull(int node, int l, int r) {
    if (cnt[node] > 0) len[node] = ys[r + 1] - ys[l];
    else if (l == r) len[node] = 0;
    else len[node] = len[node * 2] + len[node * 2 + 1];
}

// range over elementary y-intervals [ql, qr] (interval i is [ys[i], ys[i+1]))
void upd(int node, int l, int r, int ql, int qr, int delta) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) {
        cnt[node] += delta;
        pull(node, l, r);
        return;
    }
    int mid = (l + r) / 2;
    upd(node * 2, l, mid, ql, qr, delta);
    upd(node * 2 + 1, mid + 1, r, ql, qr, delta);
    pull(node, l, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<Event> ev;
    ev.reserve(2LL * n);
    ys.reserve(2LL * n);
    for (int i = 0; i < n; i++) {
        long long lx, ly, hx, hy;
        cin >> lx >> ly >> hx >> hy;
        if (lx > hx) swap(lx, hx);
        if (ly > hy) swap(ly, hy);
        if (lx == hx || ly == hy) continue;
        ys.push_back(ly);
        ys.push_back(hy);
        ev.push_back({lx, ly, hy, +1});
        ev.push_back({hx, ly, hy, -1});
    }
    if (ev.empty()) {
        cout << 0 << "\n";
        return 0;
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    sort(ev.begin(), ev.end());
    int m = (int)ys.size() - 1; // number of elementary intervals
    cnt.assign(4 * m, 0);
    len.assign(4 * m, 0);
    long long area = 0;
    long long prevX = ev[0].x;
    for (auto& e : ev) {
        area += len[1] * (e.x - prevX);
        prevX = e.x;
        int lo = lower_bound(ys.begin(), ys.end(), e.y1) - ys.begin();
        int hi = lower_bound(ys.begin(), ys.end(), e.y2) - ys.begin() - 1;
        if (lo <= hi) upd(1, 0, m - 1, lo, hi, e.delta);
    }
    cout << area << "\n";
    return 0;
}
