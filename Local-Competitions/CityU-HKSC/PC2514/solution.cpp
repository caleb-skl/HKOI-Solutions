#include <bits/stdc++.h>
using namespace std;

// PC2514: the taken set after any number of rounds is
// always an A-prefix union a B-prefix of the two preference
// orders, so the state is two pointers. Alice should move
// whenever her most-preferred remaining candy is not one
// of Bob's required candies C: her takes only clear the
// way and can never force Bob into extra takes. When her
// best remaining candy IS in C she is blocked, and Bob's
// move is forced — he takes his own best remaining candy
// (a C candy if the way is clear, otherwise a blocker he
// has to take himself). Counting Bob's moves in this
// simulation gives his minimum possible total; the answer
// is N minus that.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    for (int i = 0; i < N; i++) cin >> B[i];
    int K;
    cin >> K;
    vector<char> isC(N + 1, 0);
    for (int i = 0; i < K; i++) {
        int c;
        cin >> c;
        isC[c] = 1;
    }
    vector<char> taken(N + 1, 0);
    int aPtr = 0, bPtr = 0;  // prefixes of A / B fully taken
    long long bobMoves = 0;
    int takenCount = 0;
    while (takenCount < N) {
        while (aPtr < N && taken[A[aPtr]]) aPtr++;
        if (aPtr < N && !isC[A[aPtr]]) {
            taken[A[aPtr]] = 1;
            takenCount++;
        } else {
            while (bPtr < N && taken[B[bPtr]]) bPtr++;
            // bPtr < N must hold: an untaken candy remains
            taken[B[bPtr]] = 1;
            takenCount++;
            bobMoves++;
        }
    }
    cout << N - bobMoves << "\n";
    return 0;
}
