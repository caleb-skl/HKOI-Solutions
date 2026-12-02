// M2201 Wordle
// A candidate word is a possible answer iff it matches
// every guess's pattern literally: G = same letter here,
// Y = letter occurs in the word but not here, B = letter
// does not occur in the word.  All words have distinct
// letters, so no multiplicity rules are needed.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<string> cand(N);
    for (auto& w : cand) cin >> w;
    vector<string> g(M), pat(M);
    for (int i = 0; i < M; i++) cin >> g[i] >> pat[i];
    vector<string> ans;
    for (auto& w : cand) {
        bool ok = true;
        for (int i = 0; i < M && ok; i++) {
            bool present[26] = {};
            for (char ch : w) present[ch - 'A'] = true;
            for (int j = 0; j < 5; j++) {
                char gl = g[i][j];
                if (pat[i][j] == 'G') { if (w[j] != gl) ok = false; }
                else if (pat[i][j] == 'Y') { if (w[j] == gl || !present[gl - 'A']) ok = false; }
                else { if (present[gl - 'A']) ok = false; }
            }
        }
        if (ok) ans.push_back(w);
    }
    if (ans.empty()) cout << "No solution\n";
    else for (auto& w : ans) cout << w << "\n";
    return 0;
}
