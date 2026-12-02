#include <bits/stdc++.h>
using namespace std;

// NP1411: rock-paper-scissors-lizard-Spock. Gestures
// 0 scissors, 1 rock, 2 paper, 3 lizard, 4 Spock. The
// judge's Table 1 prints only the upper triangle; the rest
// is the antisymmetric completion, i.e. the standard game:
// scissors beats paper and lizard; rock beats scissors and
// lizard; paper beats rock and Spock; lizard beats paper
// and Spock; Spock beats rock and scissors.
// win[a][b] = 1 iff a beats b.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("rps.in", "r", stdin)) return 0;
    if (!freopen("rps.out", "w", stdout)) return 0;
    static const int win[5][5] = {
        {0, 0, 1, 1, 0},
        {1, 0, 0, 1, 0},
        {0, 1, 0, 0, 1},
        {0, 0, 1, 0, 1},
        {1, 1, 0, 0, 0},
    };
    int N, NA, NB;
    if (!(cin >> N >> NA >> NB)) return 0;
    vector<int> A(NA), B(NB);
    for (int i = 0; i < NA; i++) cin >> A[i];
    for (int i = 0; i < NB; i++) cin >> B[i];
    long long sa = 0, sb = 0;
    for (int i = 0; i < N; i++) {
        int a = A[i % NA], b = B[i % NB];
        sa += win[a][b];
        sb += win[b][a];
    }
    cout << sa << ' ' << sb << "\n";
    return 0;
}
