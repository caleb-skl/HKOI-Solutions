// M0814 HKOI Online Contest System
// A task's score is 100 if it was ever accepted (a submission
// with F = 0), minus 10 for each failure, where each submission
// line for the task contributes its F value to the failure
// count; a task that was never accepted scores 0.  Output is a
// two-column table: the task name left-aligned in a field as
// wide as the longest name, exactly one space, then the score
// right-aligned in a field as wide as the widest score (the
// sample's lines are all exactly 30 characters:
// "%-26s %3d").  The statement does not say whether failures
// after an acceptance count (they are counted here -- the
// wording is "each failure for that task") and gives no floor
// for the score.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, L;
    if (!(cin >> N >> L)) return 0;
    string line;
    getline(cin, line); // consume end of first line
    vector<string> names(N);
    size_t nameW = 0;
    unordered_map<string, int> idx;
    for (int i = 0; i < N; i++) {
        getline(cin, names[i]);
        if (!names[i].empty() && names[i].back() == '\r') names[i].pop_back();
        idx[names[i]] = i;
        nameW = max(nameW, names[i].size());
    }
    vector<long long> fails(N, 0);
    vector<int> accepted(N, 0);
    for (int i = 0; i < L; i++) {
        getline(cin, line);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        // last token is F; the rest is the task name
        size_t sp = line.rfind(' ');
        if (sp == string::npos) continue;
        string nm = line.substr(0, sp);
        long long f = stoll(line.substr(sp + 1));
        auto it = idx.find(nm);
        if (it == idx.end()) continue;
        fails[it->second] += f;
        if (f == 0) accepted[it->second] = 1;
    }
    vector<long long> score(N, 0);
    size_t scoreW = 0;
    for (int i = 0; i < N; i++) {
        if (accepted[i]) score[i] = 100 - 10 * fails[i];
        scoreW = max(scoreW, to_string(score[i]).size());
    }
    for (int i = 0; i < N; i++) {
        cout << left << setw((int)nameW) << names[i] << ' '
             << right << setw((int)scoreW) << score[i] << "\n";
    }
    return 0;
}
