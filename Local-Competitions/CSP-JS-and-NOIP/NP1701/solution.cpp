#include <bits/stdc++.h>
using namespace std;

// NP1701 Score: total = A*20% + B*30% + C*50%, printed as an
// integer. Computed in integer arithmetic as (2A + 3B + 5C) / 10
// (the statement states no rounding rule; this is the standard
// reading of the NOIP original).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("score.in", "r", stdin)) return 0;
    if (!freopen("score.out", "w", stdout)) return 0;
    long long A, B, C;
    if (!(cin >> A >> B >> C)) return 0;
    cout << (2 * A + 3 * B + 5 * C) / 10 << "\n";
    return 0;
}
