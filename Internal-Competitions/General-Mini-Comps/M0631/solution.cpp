// M0631 Expander
// Expand the target letter by recursively substituting the
// definitions A = B op C (op is - or /) until only digits
// remain, using the fewest parentheses.  With only - and /,
// both non-associative, the rule for a child expansion E used
// inside a parent operation is:
//   - left operand:  parentheses iff E's top operator has
//     lower precedence than the parent's -- i.e. E is a
//     difference used as the left operand of a division.
//     (a-b)-c = a-b-c and (a/b)/c = a/b/c need none.)
//   - right operand: parentheses iff E has any top operator at
//     all -- a-(b-c), a-(b/c), a/(b-c), a/(b/c) all change
//     meaning or parse differently without them.
// A digit needs none.  This reproduces both samples:
// B = A-A with A = 2-3 -> B = 2-3-(2-3); a = b/c with b = 2-4,
// c = 2/4 -> a = (2-4)/(2/4).  Output "X=<expansion>".
#include <bits/stdc++.h>
using namespace std;

struct Def {
    char lhsOp;      // '-' or '/'
    char t1, t2;     // digit or letter
    bool isDigit1, isDigit2;
};
static map<char, Def> defs;

// returns {expanded string, top operator ('-','/' or 0 for a digit)}
static pair<string, char> expand(char letter) {
    const Def& d = defs[letter];
    auto term = [&](char t, bool isDigit, bool isLeft) -> string {
        if (isDigit) return string(1, t);
        auto sub = expand(t);
        char top = sub.second;
        bool paren = false;
        if (top != 0) {
            if (isLeft) paren = (d.lhsOp == '/' && top == '-');
            else paren = true;
        }
        return paren ? "(" + sub.first + ")" : sub.first;
    };
    string s = term(d.t1, d.isDigit1, true) + d.lhsOp + term(d.t2, d.isDigit2, false);
    return {s, d.lhsOp};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    string line;
    for (int i = 0; i < n; i++) {
        cin >> line;
        // form: A=B-C or A=B/C  (positions: 0 letter, 1 '=', 2 term, 3 op, 4 term)
        Def d;
        d.lhsOp = line[3];
        d.t1 = line[2];
        d.t2 = line[4];
        d.isDigit1 = isdigit((unsigned char)d.t1);
        d.isDigit2 = isdigit((unsigned char)d.t2);
        defs[line[0]] = d;
    }
    char target;
    cin >> target;
    auto res = expand(target);
    cout << target << "=" << res.first << "\n";
    return 0;
}
