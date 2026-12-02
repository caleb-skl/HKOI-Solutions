// M0912 Users' Preferences
// For each of the M criteria, find the majority preference: the
// value given by more than half of the N users (guaranteed to
// exist).  One Boyer-Moore majority-vote pass per column over
// the stored matrix (N * M <= 5,000,000 entries).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> a((size_t)N * M);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) cin >> a[(size_t)i * M + j];
    for (int j = 0; j < M; j++) {
        int cand = 0, cnt = 0;
        for (int i = 0; i < N; i++) {
            int v = a[(size_t)i * M + j];
            if (cnt == 0) { cand = v; cnt = 1; }
            else if (v == cand) cnt++;
            else cnt--;
        }
        if (j) cout << ' ';
        cout << cand;
    }
    cout << "\n";
    return 0;
}
