// M2302 Valentine LED Square
// All points must lie on the border of an axis-aligned
// square.  Let the bounding box have width W and height H
// and D = max(W, H).  If any solution exists, one exists
// with side exactly D: when W >= H the left/right sides are
// forced to minX/maxX, and any interior-X point (which can
// only sit on a horizontal side of any covering square)
// pins the bottom side to one of two candidate values;
// symmetric when H > W.  Try the candidates (at most two)
// and check every point.  The degenerate case D = 0 (a
// single point) takes a unit square at the point.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> X(N), Y(N);
    long long minX = (long long)4e18, maxX = -(long long)4e18, minY = (long long)4e18, maxY = -(long long)4e18;
    for (int i = 0; i < N; i++) {
        cin >> X[i] >> Y[i];
        minX = min(minX, X[i]); maxX = max(maxX, X[i]);
        minY = min(minY, Y[i]); maxY = max(maxY, Y[i]);
    }
    long long W = maxX - minX, H = maxY - minY, D = max(W, H);
    if (D == 0) {
        cout << minX << ' ' << minX + 1 << ' ' << minY << ' ' << minY + 1 << "\n";
        return 0;
    }
    auto onBorder = [&](long long x, long long y, long long x1, long long y1, long long s) {
        return x >= x1 && x <= x1 + s && y >= y1 && y <= y1 + s &&
               (x == x1 || x == x1 + s || y == y1 || y == y1 + s);
    };
    if (W >= H) {
        long long x1 = minX;
        long long pin = -1;
        for (int i = 0; i < N; i++) if (X[i] > minX && X[i] < maxX) { pin = Y[i]; break; }
        vector<long long> cand;
        if (pin == -1) cand = {minY};
        else cand = {pin, pin - D};
        for (long long y1 : cand) {
            if (y1 < maxY - D || y1 > minY) continue;
            bool ok = true;
            for (int i = 0; i < N && ok; i++) ok = onBorder(X[i], Y[i], x1, y1, D);
            if (ok) { cout << x1 << ' ' << x1 + D << ' ' << y1 << ' ' << y1 + D << "\n"; return 0; }
        }
        cout << "Impossible\n";
    } else {
        long long y1 = minY;
        long long pin = -1;
        for (int i = 0; i < N; i++) if (Y[i] > minY && Y[i] < maxY) { pin = X[i]; break; }
        vector<long long> cand;
        if (pin == -1) cand = {minX};
        else cand = {pin, pin - D};
        for (long long x1 : cand) {
            if (x1 < maxX - D || x1 > minX) continue;
            bool ok = true;
            for (int i = 0; i < N && ok; i++) ok = onBorder(X[i], Y[i], x1, y1, D);
            if (ok) { cout << x1 << ' ' << x1 + D << ' ' << y1 << ' ' << y1 + D << "\n"; return 0; }
        }
        cout << "Impossible\n";
    }
    return 0;
}
