#include <bits/stdc++.h>
using namespace std;

// PC2522: you keep one hand and the opponent keeps one
// hand; to guarantee a win, your kept symbol must beat
// BOTH of the opponent's symbols (whichever they keep).
// No symbol beats two distinct symbols, so a round can be
// guaranteed only when the opponent's two hands agree:
// {R,R} needs a Paper, {P,P} needs a Scissors, {S,S} needs
// a Rock. The second hand and all other rounds are filler,
// so with X Rocks, Y Papers and Z Scissors available the
// answer is min(#RR, Y) + min(#PP, Z) + min(#SS, X).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    string L, R;
    cin >> L >> R;
    long long nRR = 0, nPP = 0, nSS = 0;
    for (int i = 0; i < N; i++) {
        if (L[i] != R[i]) continue;
        if (L[i] == 'R') nRR++;
        else if (L[i] == 'P') nPP++;
        else nSS++;
    }
    while (Q--) {
        long long X, Y, Z;
        cin >> X >> Y >> Z;
        cout << min(nRR, Y) + min(nPP, Z) + min(nSS, X) << "\n";
    }
    return 0;
}
