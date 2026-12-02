// M26CE Erase The Maximums
// Key observation: on a row turn, the row that is erased is the row
// containing the largest still-remaining cell (that cell is its row's
// maximum, and every other row's maximum is smaller). Symmetrically,
// on a column turn the column containing the largest remaining cell
// is erased. So scanning the values from N^2 down to 1 and always
// skipping cells in already-erased rows/columns reproduces the game.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    int NN = N * N;
    vector<int> posR(NN + 1), posC(NN + 1);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int a;
            cin >> a;
            posR[a] = i;
            posC[a] = j;
        }
    }
    vector<char> rowGone(N, 0), colGone(N, 0);
    string out;
    out.reserve((2 * N) * 8);
    int v = NN;
    for (int turn = 0; turn < 2 * N - 1; turn++) {
        while (v >= 1 && (rowGone[posR[v]] || colGone[posC[v]])) v--;
        // v >= 1 always: an unerased row/column pair remains.
        if (turn % 2 == 0) { // Alice: erase a row
            int r = posR[v];
            rowGone[r] = 1;
            out += "Row " + to_string(r + 1) + "\n";
        } else { // Bob: erase a column
            int c = posC[v];
            colGone[c] = 1;
            out += "Col " + to_string(c + 1) + "\n";
        }
    }
    cout << out;
    return 0;
}
