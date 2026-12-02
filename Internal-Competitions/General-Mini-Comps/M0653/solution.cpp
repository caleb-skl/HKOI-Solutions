// M0653 Rectangles
// Total area covered by up to 1000 axis-parallel rectangles
// (given by either diagonal, coordinates 0..32767).  Sweep
// over x-slabs from coordinate compression: for each slab,
// merge the y-intervals of the rectangles spanning it and
// accumulate width * covered height.  64-bit area.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    struct R { int x1, y1, x2, y2; };
    vector<R> rs;
    vector<int> xs;
    for (int i = 0; i < N; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        R r{min(x1, x2), min(y1, y2), max(x1, x2), max(y1, y2)};
        if (r.x1 == r.x2 || r.y1 == r.y2) continue;
        rs.push_back(r);
        xs.push_back(r.x1);
        xs.push_back(r.x2);
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    long long area = 0;
    vector<pair<int, int>> iv;
    for (size_t xi = 0; xi + 1 < xs.size(); xi++) {
        int xa = xs[xi], xb = xs[xi + 1];
        iv.clear();
        for (auto& r : rs)
            if (r.x1 <= xa && xb <= r.x2) iv.push_back({r.y1, r.y2});
        if (iv.empty()) continue;
        sort(iv.begin(), iv.end());
        long long covered = 0;
        int cs = iv[0].first, ce = iv[0].second;
        for (size_t k = 1; k < iv.size(); k++) {
            if (iv[k].first > ce) {
                covered += ce - cs;
                cs = iv[k].first;
                ce = iv[k].second;
            } else {
                ce = max(ce, iv[k].second);
            }
        }
        covered += ce - cs;
        area += (long long)(xb - xa) * covered;
    }
    cout << area << "\n";
    return 0;
}
