// M25DE Ping Pong Pinball II
// N balls fall independently and uniformly into 5 slots and stack.
// A vertical line is a slot with >= 5 balls; a horizontal line at
// some height exists iff every slot is non-empty (the minimum slot
// count is the highest full row). So the player loses iff every
// slot has at most 4 balls AND some slot is empty. With 5 slots
// that forces N <= 20 (and N <= 4 can never win), so for
// 5 <= N <= 20 enumerate the slot-count compositions and weight
// them by multinomial coefficients.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    cout << setprecision(12) << fixed;
    if (N <= 4) { cout << 0.0 << "\n"; return 0; }
    if (N >= 21) { cout << 1.0 << "\n"; return 0; }
    int n = (int)N;
    long double fact[21];
    fact[0] = 1;
    for (int i = 1; i <= 20; i++) fact[i] = fact[i - 1] * i;
    long double win = 0;
    // compositions c1+...+c5 = n
    for (int c1 = 0; c1 <= n; c1++)
    for (int c2 = 0; c2 <= n - c1; c2++)
    for (int c3 = 0; c3 <= n - c1 - c2; c3++)
    for (int c4 = 0; c4 <= n - c1 - c2 - c3; c4++) {
        int c5 = n - c1 - c2 - c3 - c4;
        int cs[5] = {c1, c2, c3, c4, c5};
        int mn = *min_element(cs, cs + 5), mx = *max_element(cs, cs + 5);
        if (mn >= 1 || mx >= 5) {
            long double w = fact[n];
            for (int c : cs) w /= fact[c];
            win += w;
        }
    }
    long double total = 1;
    for (int i = 0; i < n; i++) total *= 5.0L;
    cout << (double)(win / total) << "\n";
    return 0;
}
