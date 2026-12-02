#include <bits/stdc++.h>
using namespace std;

// PC2512: the temperatures are non-decreasing and
// T_cold < T_hot, so the cold days form a prefix of the
// sequence and the hot days a suffix. The closest cold/hot
// pair is therefore the last cold day and the first hot
// day, and the answer is the difference of their indices
// (the page's worked example fixes this meaning: day 1 to
// day 4 counts as 3).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long Tc, Th;
    cin >> Tc >> Th;
    int lastCold = -1, firstHot = -1;
    for (int i = 0; i < N; i++) {
        long long t;
        cin >> t;
        if (t <= Tc) lastCold = i;
        if (t >= Th && firstHot < 0) firstHot = i;
    }
    cout << firstHot - lastCold << "\n";
    return 0;
}
