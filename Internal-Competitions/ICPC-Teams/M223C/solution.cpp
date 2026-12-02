// M223C Controlled Roll
// Simulate the die rotations exactly as defined in the
// statement. Faces are stored as (top, bottom, left, right,
// front, back).
//   U: left/right fixed; new top = old back, new front = old
//      top, new bottom = old front, new back = old bottom.
//   L: front/back fixed; new top = old left, new right = old
//      top, new bottom = old right, new left = old bottom.
//   D is the reverse of U, R is the reverse of L.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long top, bottom, left, right, front, back;
    cin >> top >> bottom >> left >> right >> front >> back;
    string S;
    cin >> S;
    for (char c : S) {
        long long t;
        if (c == 'U') {
            t = top; top = back; back = bottom; bottom = front; front = t;
        } else if (c == 'D') {
            t = top; top = front; front = bottom; bottom = back; back = t;
        } else if (c == 'L') {
            t = top; top = left; left = bottom; bottom = right; right = t;
        } else if (c == 'R') {
            t = top; top = right; right = bottom; bottom = left; left = t;
        }
    }
    cout << top << ' ' << bottom << ' ' << left << ' ' << right << ' '
         << front << ' ' << back << "\n";
    return 0;
}
