// M25AB Ping Pong Pinball
// 5 slots, balls stack bottom-up. C_i balls are already in slot i
// (sum C_i = 3); place 2 more balls (choose a slot for each).
// A vertical line of k = some slot holding at least k balls.
// A horizontal line of k = k consecutive slots all holding a ball
// at some common height h. Grand prize: a line of 5; basic: 4.
// Brute force over the 15 placements of the two balls.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long C[5];
    for (int i = 0; i < 5; i++) if (!(cin >> C[i])) return 0;

    auto hasLine = [&](const long long D[5], int k) {
        for (int i = 0; i < 5; i++) if (D[i] >= k) return true;      // vertical
        for (int h = 1; h <= 5; h++)                                  // horizontal
            for (int s = 0; s + k <= 5; s++) {
                bool ok = true;
                for (int j = s; j < s + k; j++) if (D[j] < h) ok = false;
                if (ok) return true;
            }
        return false;
    };

    bool grand = false, basic = false;
    for (int a = 0; a < 5; a++) for (int b = a; b < 5; b++) {
        long long D[5];
        for (int i = 0; i < 5; i++) D[i] = C[i];
        D[a]++; D[b]++;
        if (hasLine(D, 5)) grand = true;
        if (hasLine(D, 4)) basic = true;
    }
    if (grand) cout << "op\n";
    else if (basic) cout << "add oil\n";
    else cout << "gg\n";
    return 0;
}
