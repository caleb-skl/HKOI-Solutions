// M1211 Course II
// Find the course taken by the most students; print its name, the
// number of students who took it, and those students' names in
// alphabetical order.  A student recorded twice for the same course
// still counts once (a set per course is kept).  Ties between
// courses are not resolved by the statement; the first course in
// input order attaining the maximum is used.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;
    vector<string> students(N), courses(M);
    for (int i = 0; i < N; i++) cin >> students[i];
    for (int i = 0; i < M; i++) cin >> courses[i];
    unordered_map<string, int> cidx;
    for (int i = 0; i < M; i++) cidx[courses[i]] = i;
    vector<set<string>> takers(M);
    for (int i = 0; i < K; i++) {
        string s, c;
        cin >> s >> c;
        auto it = cidx.find(c);
        if (it != cidx.end()) takers[it->second].insert(s);
    }
    int best = 0;
    for (int i = 1; i < M; i++) {
        if ((int)takers[i].size() > (int)takers[best].size()) best = i;
    }
    cout << courses[best] << "\n" << takers[best].size() << "\n";
    vector<string> names(takers[best].begin(), takers[best].end());
    sort(names.begin(), names.end());
    for (auto& nm : names) cout << nm << "\n";
    return 0;
}
