#include <bits/stdc++.h>
using namespace std;

// PC2421: count how many notes fall into each of the 12
// pitch classes (pitch mod 12); a scale's match count is
// the sum of the class frequencies over the classes it
// contains. Output the index of the best scale, breaking
// ties towards the easiest (smallest index).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    long long freq[12] = {0};
    for (int i = 0; i < N; i++) {
        int p;
        cin >> p;
        freq[p % 12]++;
    }
    long long bestScore = -1;
    int bestIdx = 1;
    for (int j = 1; j <= M; j++) {
        int C;
        cin >> C;
        long long score = 0;
        for (int k = 0; k < C; k++) {
            int a;
            cin >> a;
            score += freq[a];
        }
        if (score > bestScore) {
            bestScore = score;
            bestIdx = j;
        }
    }
    cout << bestIdx << "\n";
    return 0;
}
