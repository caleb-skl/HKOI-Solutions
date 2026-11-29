#include <bits/stdc++.h>
using namespace std;

// M2553 Walk of Life (C++20 function task). Exact breadth-first
// search over (vertex, balance) states: stepping onto '(' adds 1 and
// onto ')' subtracts 1, the balance may never drop below 0, and
// reaching (end, 0) yields a walk whose brackets form a correct
// bracket sequence (reconstructed through parent pointers and
// verified before being returned). The statement guarantees that if
// a walk of life exists, one with at most 2*10^6 vertices exists, so
// the search depth is capped there; a state budget guards the
// running time on adversarial grids.

optional<vector<pair<int, int>>> construct_walk(int N, int Sr, int Sc, int Er, int Ec, vector<vector<char>> B) {
    auto vid = [&](int r, int c) { return r * (r + 1) / 2 + c; };
    int V = N * (N + 1) / 2;
    vector<int> val(V);
    for (int r = 0; r < N; r++) for (int c = 0; c <= r; c++) val[vid(r, c)] = (B[r][c] == '(') ? 1 : -1;
    int S = vid(Sr, Sc), E = vid(Er, Ec);
    if (val[S] != 1 || val[E] != -1) return nullopt;
    vector<pair<int, int>> coord(V);
    for (int r = 0; r < N; r++) for (int c = 0; c <= r; c++) coord[vid(r, c)] = {r, c};
    const int DR[6] = {0, 0, 1, 1, -1, -1};
    const int DC[6] = {-1, 1, 0, 1, 0, -1};
    vector<vector<int>> adj(V);
    for (int r = 0; r < N; r++) for (int c = 0; c <= r; c++) {
        int v = vid(r, c);
        for (int d = 0; d < 6; d++) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nr >= N || nc < 0 || nc > nr) continue;
            adj[v].push_back(vid(nr, nc));
        }
    }
    const int MAXLEN = 2000000;
    const size_t BUDGET = 60000000;
    struct State { int v, b, parent, depth; };
    vector<State> states;
    states.reserve(1 << 20);
    unordered_map<long long, int> seen;
    seen.reserve(1 << 20);
    auto key = [&](int v, int b) { return (static_cast<long long>(v) << 21) | (unsigned)b; };
    queue<int> q;
    states.push_back({S, 1, -1, 1});
    seen[key(S, 1)] = 0;
    q.push(0);
    int found = -1;
    while (!q.empty()) {
        int si = q.front(); q.pop();
        State st = states[si];
        if (st.v == E && st.b == 0) { found = si; break; }
        if (st.depth >= MAXLEN) continue;
        for (int w : adj[st.v]) {
            int nb = st.b + val[w];
            if (nb < 0) continue;
            long long k = key(w, nb);
            if (seen.count(k)) continue;
            int ni = (int)states.size();
            seen[k] = ni;
            states.push_back({w, nb, si, st.depth + 1});
            q.push(ni);
            if (states.size() > BUDGET) return nullopt;
        }
    }
    if (found < 0) return nullopt;
    vector<pair<int, int>> walk;
    for (int si = found; si >= 0; si = states[si].parent) walk.push_back(coord[states[si].v]);
    reverse(walk.begin(), walk.end());
    // verify: endpoints, adjacency, and the bracket sequence is a CBS
    if ((int)walk.size() > MAXLEN) return nullopt;
    if (walk.front() != make_pair(Sr, Sc) || walk.back() != make_pair(Er, Ec)) return nullopt;
    long long bal = 0;
    for (size_t i = 0; i < walk.size(); i++) {
        if (i) {
            bool ok = false;
            for (int d = 0; d < 6; d++)
                if (walk[i].first == walk[i - 1].first + DR[d] && walk[i].second == walk[i - 1].second + DC[d]) ok = true;
            if (!ok) return nullopt;
        }
        bal += val[vid(walk[i].first, walk[i].second)];
        if (bal < 0) return nullopt;
    }
    if (bal != 0) return nullopt;
    return walk;
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Sr, Sc, Er, Ec;
    if (!(cin >> N >> Sr >> Sc >> Er >> Ec)) return 0;
    vector<vector<char>> B(N, vector<char>(N, ' '));
    for (int r = 0; r < N; r++) {
        string s; cin >> s;
        for (int c = 0; c <= r && c < (int)s.size(); c++) B[r][c] = s[c];
    }
    auto ans = construct_walk(N, Sr, Sc, Er, Ec, B);
    if (!ans) { cout << "Impossible\n"; return 0; }
    cout << "Possible\n" << ans->size() << "\n";
    for (auto &p : *ans) cout << p.first << ' ' << p.second << "\n";
    return 0;
}
#endif
