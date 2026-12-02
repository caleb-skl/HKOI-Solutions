// M0652 Museum
// Shortest interval [X, Y] containing at least one painting
// by every one of the M artists: sliding window with artist
// counts, N up to 1,000,000, M up to 2,000.  Every artist is
// guaranteed to appear at least once.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    vector<int> cnt(M + 1, 0);
    int have = 0;
    int bestLen = N + 1, bestX = 1, bestY = N;
    int left = 0;
    for (int right = 0; right < N; right++) {
        if (cnt[A[right]]++ == 0) have++;
        while (have == M) {
            int len = right - left + 1;
            if (len < bestLen) {
                bestLen = len;
                bestX = left + 1;
                bestY = right + 1;
            }
            if (--cnt[A[left]] == 0) have--;
            left++;
        }
    }
    cout << bestX << ' ' << bestY << "\n";
    return 0;
}
