// M0433 HKOI Judge
// Kao (the last trainee) wants the strictly highest total,
// where a task solved by P trainees scores 1000/sqrt(P) for
// each solver and P is counted after Kao's extra solves.
// N, M <= 15, so enumerate the subsets of tasks Kao has not
// solved, smallest first (combinations in lexicographic
// order); for each, recompute every trainee's total with the
// updated P values and test whether Kao is strictly top.
// Print the minimum count and the task IDs, or "Impossible"
// (which happens exactly when another trainee has also
// solved everything: Kao's full total can then only tie).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<int>> solved(N);
    vector<vector<char>> has(N, vector<char>(M + 1, 0));
    for (int i = 0; i < N; i++) {
        int K;
        cin >> K;
        for (int j = 0; j < K; j++) {
            int t;
            cin >> t;
            solved[i].push_back(t);
            has[i][t] = 1;
        }
    }
    int kao = N - 1;
    vector<int> cand; // tasks Kao has not solved
    for (int t = 1; t <= M; t++) if (!has[kao][t]) cand.push_back(t);
    vector<int> P(M + 1, 0);
    for (int i = 0; i < N; i++) for (int t : solved[i]) P[t]++;
    auto kaoStrictlyTop = [&](const vector<int>& extra) {
        vector<int> P2 = P;
        vector<char> kaoHas = has[kao];
        for (int t : extra) { P2[t]++; kaoHas[t] = 1; }
        vector<long double> score(M + 1, 0);
        for (int t = 1; t <= M; t++) if (P2[t]) score[t] = 1000.0L / sqrt((long double)P2[t]);
        long double kaoTotal = 0;
        for (int t = 1; t <= M; t++) if (kaoHas[t]) kaoTotal += score[t];
        for (int i = 0; i < N; i++) {
            if (i == kao) continue;
            long double tot = 0;
            for (int t : solved[i]) tot += score[t];
            if (!(kaoTotal > tot + 1e-12L)) return false;
        }
        return true;
    };
    int C = (int)cand.size();
    for (int k = 0; k <= C; k++) {
        vector<int> idx(k);
        iota(idx.begin(), idx.end(), 0);
        while (true) {
            vector<int> extra;
            for (int i : idx) extra.push_back(cand[i]);
            if (kaoStrictlyTop(extra)) {
                cout << k << "\n";
                for (int i = 0; i < k; i++) {
                    if (i) cout << ' ';
                    cout << extra[i];
                }
                if (k) cout << "\n";
                else cout << "\n";
                return 0;
            }
            // next combination in lexicographic order
            int i = k - 1;
            while (i >= 0 && idx[i] == C - k + i) i--;
            if (i < 0) break;
            idx[i]++;
            for (int j = i + 1; j < k; j++) idx[j] = idx[j - 1] + 1;
        }
    }
    cout << "Impossible\n";
    return 0;
}
