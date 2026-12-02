#include <bits/stdc++.h>
using namespace std;

// NP1611: walk the circle. Positions are given anticlockwise;
// index increases anticlockwise. Facing in (0): left is
// clockwise (-1), right is anticlockwise (+1). Facing out (1)
// reverses both. Instruction a=0 is left, a=1 is right.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("toy.in", "r", stdin)) return 0;
    if (!freopen("toy.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> facing(n);
    vector<string> occ(n);
    for (int i = 0; i < n; i++) cin >> facing[i] >> occ[i];
    int pos = 0;
    for (int i = 0; i < m; i++) {
        int a, s;
        cin >> a >> s;
        int step;
        if (a == 0) step = (facing[pos] == 0 ? -s : s);   // left
        else        step = (facing[pos] == 0 ? s : -s);   // right
        pos = ((pos + step) % n + n) % n;
    }
    cout << occ[pos] << "\n";
    return 0;
}
