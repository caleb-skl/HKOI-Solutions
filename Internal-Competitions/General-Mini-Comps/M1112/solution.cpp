// M1112 Expand
// Expressions are built from digits and brackets: d(q) means the
// expansion of q repeated d times, where d is a single digit; a
// digit NOT immediately followed by '(' is a literal digit of the
// expansion.  Parentheses may be empty and may nest, and a zero
// multiplier erases its bracket (all of this is shown by the
// samples).  Count how many times each digit 0-9 occurs in the
// fully expanded result, without building it: a recursive-descent
// parser returns the digit-count vector of each subexpression,
// scaling by the multiplier at each bracket.
#include <bits/stdc++.h>
using namespace std;

string s;
size_t posg;

array<long long, 10> parseExpr() {
    array<long long, 10> cnt{};
    cnt.fill(0);
    while (posg < s.size() && s[posg] != ')') {
        int d = s[posg] - '0';
        if (posg + 1 < s.size() && s[posg + 1] == '(') {
            posg += 2; // consume digit and '('
            auto inner = parseExpr();
            // posg now at ')'
            posg++; // consume ')'
            for (int i = 0; i < 10; i++) cnt[i] += inner[i] * d;
        } else {
            cnt[d]++;
            posg++;
        }
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> s)) return 0;
    posg = 0;
    auto cnt = parseExpr();
    for (int i = 0; i < 10; i++) {
        if (i) cout << ' ';
        cout << cnt[i];
    }
    cout << "\n";
    return 0;
}
