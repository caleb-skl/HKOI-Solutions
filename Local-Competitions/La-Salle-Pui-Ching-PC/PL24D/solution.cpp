#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    auto tid = [](char c) {
        switch (c) {
            case 'F': return 0;
            case 'W': return 1;
            case 'L': return 2;
            case 'E': return 3;
            default: return 4; // 'G'
        }
    };
    // effectiveness x2, rows = attack F W L E G, cols = defender F W L E G
    const int eff2[5][5] = {
        {1, 1, 4, 2, 2},
        {4, 1, 1, 2, 4},
        {1, 4, 1, 2, 4},
        {2, 4, 1, 1, 0},
        {4, 2, 1, 4, 2},
    };
    long long best[5] = {0, 0, 0, 0, 0}; // per attack type: max Atk * BP
    for (int i = 0; i < N; i++) {
        long long A;
        cin >> A;
        for (int j = 0; j < 4; j++) {
            char c;
            long long bp;
            cin >> c >> bp;
            int t = tid(c);
            best[t] = max(best[t], A * bp);
        }
    }
    cout.setf(ios::fixed);
    cout << setprecision(10);
    for (int i = 0; i < Q; i++) {
        char c;
        long long D;
        cin >> c >> D;
        int t = tid(c);
        long long num = 0;
        for (int a = 0; a < 5; a++)
            num = max(num, best[a] * eff2[a][t]);
        double ans = (double)num / (2.0 * (double)D);
        cout << ans + 1e-12 << "\n";
    }
    return 0;
}
