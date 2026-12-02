// M1738 Equation Puzzle
// Place the 9 tiles (a multiset, each used once) into a 3x3
// grid a b c / d e f / g h i satisfying six equations:
// rows use operators 1..3, columns operators 4..6:
//   a op1 b = c,  d op2 e = f,  g op3 h = i,
//   a op4 d = g,  b op5 e = h,  c op6 f = i.
// Division is checked in the exact form a == b * c (all
// values are positive tiles). At most 9! distinct
// permutations, so plain enumeration suffices.
#include <bits/stdc++.h>
using namespace std;

bool eq(int a, char op, int b, int c) {
    switch (op) {
        case '+': return a + b == c;
        case '-': return a - b == c;
        case '*': return a * b == c;
        case '/': return a == b * c;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<int> t(9);
    for (int i = 0; i < 9; i++) if (!(cin >> t[i])) return 0;
    string ops;
    cin >> ops;
    sort(t.begin(), t.end());
    do {
        int a = t[0], b = t[1], c = t[2], d = t[3], e = t[4],
            f = t[5], g = t[6], h = t[7], i = t[8];
        if (eq(a, ops[0], b, c) && eq(d, ops[1], e, f) && eq(g, ops[2], h, i) &&
            eq(a, ops[3], d, g) && eq(b, ops[4], e, h) && eq(c, ops[5], f, i)) {
            cout << a << ' ' << b << ' ' << c << "\n";
            cout << d << ' ' << e << ' ' << f << "\n";
            cout << g << ' ' << h << ' ' << i << "\n";
            return 0;
        }
    } while (next_permutation(t.begin(), t.end()));
    cout << "No solution\n";
    return 0;
}
