#include <bits/stdc++.h>
using namespace std;

// Provided by the grader (declared in paint.h): paints soldier i black iff
// C[i] is true and returns the number of teams (maximal monochromatic runs
// in position order).
int paint(vector<bool> C);

// The number of teams for a colouring C equals 1 + (number of adjacent
// position pairs whose soldiers have different colours), so paint(C) - 1 is
// the size of the cut of C in the hidden path graph. All queries below are
// fixed in advance (non-adaptive). Singletons give every degree (the last
// one from the degree sum 2(N-1)); pairs {i, j} give the adjacency via
// cut({i,j}) = deg(i) + deg(j) - 2 * [i ~ j]; pairs involving soldier N-1
// follow from the degrees. Total queries: (N-1) + (N-1)(N-2)/2 = N(N-1)/2,
// at most 19900 for N <= 200.
vector<int> guess(int N) {
    if (N == 1) return vector<int>{0};
    auto cut = [&](const vector<int>& members) {
        vector<bool> C(N, false);
        for (int x : members) C[x] = true;
        return paint(C) - 1;
    };
    vector<int> deg(N, 0);
    long long sum = 0;
    for (int i = 0; i < N - 1; i++) {
        deg[i] = cut({i});
        sum += deg[i];
    }
    deg[N - 1] = (int)(2LL * (N - 1) - sum);
    vector<vector<int>> e(N, vector<int>(N, 0));
    for (int i = 0; i < N - 1; i++)
        for (int j = i + 1; j < N - 1; j++) {
            int c = cut({i, j});
            e[i][j] = e[j][i] = (deg[i] + deg[j] - c) / 2;
        }
    for (int i = 0; i < N - 1; i++) {
        int s = 0;
        for (int j = 0; j < N - 1; j++)
            if (j != i) s += e[i][j];
        e[i][N - 1] = e[N - 1][i] = deg[i] - s;
    }
    vector<vector<int>> adj(N);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (e[i][j]) adj[i].push_back(j);
    int start = 0;
    for (int i = 0; i < N; i++)
        if (deg[i] == 1) {
            start = i;
            break;
        }
    vector<int> P(N);
    int prev = -1, cur = start;
    for (int pos = 0; pos < N; pos++) {
        P[cur] = pos;
        int nxt = -1;
        for (int nb : adj[cur])
            if (nb != prev) nxt = nb;
        prev = cur;
        cur = nxt;
    }
    return P;
}

#ifdef LOCAL_TEST
static vector<int> atPos;
static int queries = 0;
int paint(vector<bool> C) {
    queries++;
    int teams = 0, prev = -1;
    for (int s : atPos) {
        int c = C[s] ? 1 : 0;
        if (c != prev) {
            teams++;
            prev = c;
        }
    }
    return teams;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    atPos.assign(N, 0);
    for (int i = 0; i < N; i++) {
        int p;
        cin >> p;
        atPos[p] = i;
    }
    vector<int> ans = guess(N);
    for (int i = 0; i < N; i++) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << "\nNumber of queries: " << queries << "\n";
    return 0;
}
#endif
