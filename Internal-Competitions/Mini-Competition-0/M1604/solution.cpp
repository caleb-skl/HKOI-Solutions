// M1604 Valentine Sushi
// For each dish, keep the sorted list of seats that like
// it (total entries <= 1e5).  A query (L, R, X) asks
// whether dish X's list contains a seat on the clockwise
// arc L..R (wrapping past N): binary search, checking
// [L, R] directly or [L, N] U [1, R] when wrapped.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, Q;
    if (!(cin >> N >> M >> Q)) return 0;
    vector<vector<int>> fans(M + 1);
    for (int seat = 1; seat <= N; seat++) {
        int d;
        cin >> d;
        for (int k = 0; k < d; k++) {
            int f;
            cin >> f;
            fans[f].push_back(seat); // seats read in order: already sorted
        }
    }
    while (Q--) {
        int L, R, X;
        cin >> L >> R >> X;
        const vector<int>& v = fans[X];
        bool ok = false;
        auto it = lower_bound(v.begin(), v.end(), L);
        if (L <= R) {
            ok = (it != v.end() && *it <= R);
        } else {
            ok = (it != v.end()) || (!v.empty() && v.front() <= R);
        }
        cout << (ok ? "Yes" : "No") << '\n';
    }
    return 0;
}
