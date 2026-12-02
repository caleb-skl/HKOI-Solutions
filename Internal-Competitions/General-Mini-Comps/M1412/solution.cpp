// M1412 Short Island
// Each round, everyone whose current left neighbour is taller leaves
// (simultaneously). For position i let j be the previous position with
// a greater id (previous greater element). The people strictly between
// j and i are all shorter than i, so they can never eliminate i; i is
// eliminated exactly one round after the last of them has left (by j,
// or by whoever then stands to the left of the cleared segment), and
// if someone in between never leaves, neither does i:
//   round(i) = 1 + max{ round(k) : j < k < i }   (max of empty set = 0)
//   round(i) = never, if there is no previous greater element.
// A decreasing stack maintains these segment maxima in O(n): each
// stack entry stores the maximum round over its segment (itself plus
// everything up to the next stack entry).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    const int INF = 1e9;
    vector<int> roundOf(n, 0);
    vector<pair<int, int>> st; // (id value, segment max round)
    for (int i = 0; i < n; i++) {
        int m = 0;
        while (!st.empty() && st.back().first < a[i]) {
            m = max(m, st.back().second);
            st.pop_back();
        }
        int f;
        if (st.empty()) {
            f = INF; // no taller person to the left: never leaves
        } else {
            f = (m >= INF) ? INF : m + 1;
            // the previous greater element's segment now extends to i
            st.back().second = max(st.back().second, m);
        }
        roundOf[i] = f;
        st.push_back({a[i], f});
    }
    vector<int> byId(n + 1, 0);
    for (int i = 0; i < n; i++) byId[a[i]] = (roundOf[i] >= INF ? 0 : roundOf[i]);
    for (int id = 1; id <= n; id++) {
        if (id > 1) cout << ' ';
        cout << byId[id];
    }
    cout << "\n";
    return 0;
}
