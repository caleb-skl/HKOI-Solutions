// M1312 Priest John's Busiest Day
// Wedding i runs over [S_i, T_i]; John must hold its ceremony for
// MORE than half the duration, with integral start/end, inside the
// wedding, and ceremonies may touch but not overlap. So ceremony i
// has length at least need_i = floor((T_i - S_i) / 2) + 1; using
// exactly need_i is never worse. Because need_i exceeds half the
// window, every feasible ceremony strictly covers the window's
// midpoint (S_i + T_i) / 2. Hence two ceremonies cannot share a
// midpoint, and in any feasible schedule the ceremonies appear in
// increasing midpoint order -- the order is forced. With the order
// fixed, placing each ceremony as early as possible
// (start = max(S_i, previous end)) minimises every completion time,
// so feasibility is: sort by S_i + T_i, reject equal midpoints, then
// sweep with earliest placement and check end <= T_i.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    while (cin >> N) {
        if (N == 0) break;
        struct W { int s, t, need, mid2; };
        vector<W> ws(N);
        for (int i = 0; i < N; i++) {
            cin >> ws[i].s >> ws[i].t;
            ws[i].need = (ws[i].t - ws[i].s) / 2 + 1;
            ws[i].mid2 = ws[i].s + ws[i].t;
        }
        sort(ws.begin(), ws.end(), [](const W& a, const W& b) {
            return a.mid2 < b.mid2;
        });
        bool ok = true;
        int cur = INT_MIN / 2; // end of the previous ceremony
        for (int i = 0; i < N && ok; i++) {
            if (i > 0 && ws[i].mid2 == ws[i - 1].mid2) {
                ok = false; // shared midpoint: ceremonies would overlap
                break;
            }
            int start = max(ws[i].s, cur);
            int end = start + ws[i].need;
            if (end > ws[i].t) ok = false;
            cur = end;
        }
        cout << (ok ? "YES" : "NO") << "\n";
    }
    return 0;
}
