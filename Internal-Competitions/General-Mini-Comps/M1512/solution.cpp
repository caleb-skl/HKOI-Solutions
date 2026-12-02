// M1512 2048 Game
// Turn structure (forced by the samples): each turn a new 2 arrives and
// the merging happens among the cards already in the deck; equivalently
// the deck at the end of a turn is C(previous deck) + {2}, where C is any
// merge-coarsening (merging two equal numbers into their sum, repeatedly).
// Claim: the multisets obtainable at the end of some turn are exactly
// the multisets of powers of two that contain at least one 2.
// Proof sketch: every end-of-turn deck contains the just-arrived 2.
// Conversely, induction on the total sum 2t: if the target M (sum 2t)
// contains a 2, write M = C(S) + {2} with S obtainable: if M has another
// 2, take S = M - {2}; otherwise split one element 2^e (e >= 2) of
// M - {2} into {2, 2, 4, ..., 2^(e-1)} to form S (sum 2(t-1), contains
// 2s, obtainable by induction), and merge those pieces back to 2^e.
// Since all a_i are powers of two >= 2, the sum is automatically even,
// so the criterion is simply: some a_i equals 2.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        bool hasTwo = false;
        for (int i = 0; i < N; i++) {
            long long a; cin >> a;
            if (a == 2) hasTwo = true;
        }
        cout << (hasTwo ? "Possible" : "Impossible") << "\n";
    }
    return 0;
}
