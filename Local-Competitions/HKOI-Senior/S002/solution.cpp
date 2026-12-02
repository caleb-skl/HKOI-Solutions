#include <bits/stdc++.h>
using namespace std;

// S002 Magic Triangle: levels 1..N (level r has r
// nodes); the values are a permutation of 1..M
// (M = N(N+1)/2); every non-bottom node equals the
// absolute difference of its two children. Given some
// prefilled values (0 = unknown), find a completion.
// The bottom row determines everything bottom-up, so
// backtrack over the bottom row and propagate: any
// node whose children are both known is forced, and
// is checked immediately against its prefilled value
// and against the values already used.

int N, M;
vector<vector<int>> given;   // per level, 0 = unknown
vector<vector<int>> val;     // current assignment, 0 = unset
vector<char> used;

int nodeIndex(int r, int c) { return r * (r - 1) / 2 + c; }  // r 1-based

bool propagate() {
    // repeatedly fill any node whose children are known
    bool changed = true;
    while (changed) {
        changed = false;
        for (int r = N - 1; r >= 1; r--) {
            for (int c = 1; c <= r; c++) {
                if (val[r][c] != 0) continue;
                int a = val[r + 1][c], b = val[r + 1][c + 1];
                if (a == 0 || b == 0) continue;
                int v = abs(a - b);
                if (v < 1 || v > M || used[v]) return false;
                if (given[r][c] != 0 && given[r][c] != v) return false;
                val[r][c] = v;
                used[v] = 1;
                changed = true;
            }
        }
    }
    return true;
}

bool dfs(int pos) {
    // pos: next bottom-row position (1..N) to assign
    if (pos > N) return true;
    if (val[N][pos] != 0) {
        // prefilled bottom cell: just propagate and go on
        auto savedVal = val;
        auto savedUsed = used;
        if (propagate() && dfs(pos + 1)) return true;
        val = savedVal;
        used = savedUsed;
        return false;
    }
    for (int v = 1; v <= M; v++) {
        if (used[v]) continue;
        if (given[N][pos] != 0 && given[N][pos] != v) continue;
        auto savedVal = val;
        auto savedUsed = used;
        val[N][pos] = v;
        used[v] = 1;
        if (propagate() && dfs(pos + 1)) return true;
        val = savedVal;
        used = savedUsed;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N)) return 0;
    M = N * (N + 1) / 2;
    given.assign(N + 2, {});
    val.assign(N + 2, {});
    for (int r = 1; r <= N; r++) {
        given[r].assign(r + 2, 0);
        val[r].assign(r + 2, 0);
        for (int c = 1; c <= r; c++) cin >> given[r][c];
    }
    used.assign(M + 1, 0);
    // seed prefilled bottom cells
    for (int c = 1; c <= N; c++) {
        if (given[N][c] != 0) {
            val[N][c] = given[N][c];
            used[given[N][c]] = 1;
        }
    }
    if (!dfs(1)) return 0;  // no completion (unspecified by the statement)
    for (int r = 1; r <= N; r++) {
        for (int c = 1; c <= r; c++) {
            if (c > 1) cout << ' ';
            cout << val[r][c];
        }
        cout << '\n';
    }
    return 0;
}
