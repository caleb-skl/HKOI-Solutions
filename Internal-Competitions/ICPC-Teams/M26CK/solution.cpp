// M26CK Kounterstrategy
// The score f_ab(S) - f_ba(S) telescopes: with a = 0 and b = 1,
// each adjacent pair contributes (next - current), so the score
// is (last char) - (first char) in {-1, 0, 1}. Only the first and
// last characters of S matter. Doubling SS never changes them;
// appending sets the last character; reversing (variant B) swaps
// them. Solving the resulting five-state game
// (empty / aa / ab / ba / bb) by backward induction gives, for
// both the 3-move variant A and the 4-move variant B:
//   K = 1 or K even  -> Draw
//   K odd, K >= 3    -> Alice
// (Variant A is even simpler: the first character is fixed by the
// first append forever.) See README.md for the induction table.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        long long K;
        cin >> K;
        if (K % 2 == 1 && K >= 3) cout << "Alice\n";
        else cout << "Draw\n";
    }
    return 0;
}
