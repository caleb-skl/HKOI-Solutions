// M1704 Outfit Numbers
// Each person takes their month or day value (1..31), all
// distinct, lexicographically smallest sequence.  Greedy
// person by person: try the smaller free choice, keep it
// iff the remaining people still admit a perfect matching
// (checked with augmenting paths), else take the other.
#include <bits/stdc++.h>
using namespace std;

int N;
vector<array<int, 2>> choice; // per person, distinct values
vector<char> usedVal;

// can people [from, N) be matched to values not in usedVal (plus tentative)?
bool feasible(int from, const vector<char>& blocked) {
    vector<int> matchVal(32, -1);
    function<bool(int, vector<char>&)> aug = [&](int u, vector<char>& seen) {
        for (int k = 0; k < 2; k++) {
            int v = choice[u][k];
            if (v < 0 || blocked[v] || seen[v]) continue;
            seen[v] = 1;
            if (matchVal[v] < 0 || aug(matchVal[v], seen)) {
                matchVal[v] = u;
                return true;
            }
        }
        return false;
    };
    for (int u = from; u < N; u++) {
        vector<char> seen(32, 0);
        if (!aug(u, seen)) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N)) return 0;
    choice.resize(N);
    for (int i = 0; i < N; i++) {
        int m, d;
        cin >> m >> d;
        if (m == d) choice[i] = {m, -1};
        else choice[i] = {min(m, d), max(m, d)}; // smaller first for the greedy
    }
    vector<char> blocked(32, 0);
    vector<int> ans(N, -1);
    for (int i = 0; i < N; i++) {
        bool placed = false;
        for (int k = 0; k < 2 && !placed; k++) {
            int v = choice[i][k];
            if (v < 0 || blocked[v]) continue;
            blocked[v] = 1;
            if (feasible(i + 1, blocked)) {
                ans[i] = v;
                placed = true;
            } else {
                blocked[v] = 0;
            }
        }
        if (!placed) {
            cout << "Impossible\n";
            return 0;
        }
    }
    for (int i = 0; i < N; i++) cout << ans[i] << "\n";
    return 0;
}
