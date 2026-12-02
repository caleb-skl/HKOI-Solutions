#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C;
    if (!(cin >> R >> C)) return 0;
    vector<string> grid(R);
    for (int i = 0; i < R; i++) cin >> grid[i];
    int Q;
    cin >> Q;
    vector<char> opT(Q);
    vector<int> opK(Q);
    vector<int> rowCnt(R, 0), colCnt(C, 0);
    for (int i = 0; i < Q; i++) {
        cin >> opT[i] >> opK[i];
        --opK[i];
        if (opT[i] == 'R') rowCnt[opK[i]]++;
        else colCnt[opK[i]]++;
    }
    vector<char> rowOn(R), colOn(C);
    for (int i = 0; i < R; i++) rowOn[i] = (rowCnt[i] == 0);
    for (int j = 0; j < C; j++) colOn[j] = (colCnt[j] == 0);
    vector<char> alive((size_t)R * C, 0);
    vector<int> parent((size_t)R * C, -1);
    function<int(int)> find = [&](int x) {
        int r = x;
        while (parent[r] != r) r = parent[r];
        while (parent[x] != x) {
            int nxt = parent[x];
            parent[x] = r;
            x = nxt;
        }
        return r;
    };
    long long comps = 0;
    auto addCell = [&](int r, int c) {
        size_t id = (size_t)r * C + c;
        alive[id] = 1;
        parent[id] = (int)id;
        comps++;
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            size_t nid = (size_t)nr * C + nc;
            if (!alive[nid]) continue;
            int ra = find((int)id), rb = find((int)nid);
            if (ra != rb) {
                parent[ra] = rb;
                comps--;
            }
        }
    };
    for (int i = 0; i < R; i++)
        if (rowOn[i])
            for (int j = 0; j < C; j++)
                if (colOn[j] && grid[i][j] == 'G') addCell(i, j);
    vector<long long> ans(Q);
    for (int i = Q - 1; i >= 0; i--) {
        ans[i] = comps;
        if (opT[i] == 'R') {
            int r = opK[i];
            if (--rowCnt[r] == 0) {
                rowOn[r] = 1;
                for (int j = 0; j < C; j++)
                    if (colOn[j] && grid[r][j] == 'G') addCell(r, j);
            }
        } else {
            int c = opK[i];
            if (--colCnt[c] == 0) {
                colOn[c] = 1;
                for (int r = 0; r < R; r++)
                    if (rowOn[r] && grid[r][c] == 'G') addCell(r, c);
            }
        }
    }
    for (int i = 0; i < Q; i++) cout << ans[i] << "\n";
    return 0;
}
