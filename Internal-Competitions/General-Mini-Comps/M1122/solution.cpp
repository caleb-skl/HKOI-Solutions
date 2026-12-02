// M1122 Apple Garden
// Person i wants apple A_i; if taken, they take the nearest free
// apple with a larger number, or nothing (-1) if none exists.
// Disjoint-set union "next free" structure: find(x) returns the
// smallest free apple >= x (or M+1 if none); taking apple x links
// it to find(x+1).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> parent(M + 2);
    iota(parent.begin(), parent.end(), 0);
    function<int(int)> find = [&](int x) {
        if (x > M) return M + 1;
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    };
    for (int i = 0; i < N; i++) {
        int a;
        cin >> a;
        int got = find(a);
        if (got > M) {
            cout << -1 << "\n";
        } else {
            cout << got << "\n";
            parent[got] = find(got + 1);
        }
    }
    return 0;
}
