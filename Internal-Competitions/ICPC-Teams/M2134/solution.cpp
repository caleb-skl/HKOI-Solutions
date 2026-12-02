// M2134 Easy Maths Problems
//
// Each question is an equation expr = expr built from single digits,
// '?', '+', '-', '*' and parentheses. A '?' may be replaced by any
// digit 0-9, independently. A filling is valid when the equation holds
// and every subexpression value during evaluation lies in [0, 9].
// Evaluation: parentheses first, '*' before '+'/'-', and each level
// is left-associative, so every partial result must also lie in [0, 9]
// (3*4*0 is invalid because 3*4 = 12, but 0*3*4 is fine). Count the
// valid fillings of each question, modulo 1e9+7.
//
// Parse with the two-level grammar
//   expr   := term (('+' | '-') term)*
//   term   := factor (('*') factor)*
//   factor := '(' expr ')' | digit | '?'
// and compute for every node cnt[v] (v = 0..9): the number of fillings
// of its subtree evaluating to v with all internal partial results in
// range. Leaves: a digit d gives cnt[d] = 1; '?' gives cnt[v] = 1 for
// all v. Chains are folded strictly left to right: combining the
// accumulated counts cur[] with the next operand's counts nxt[] under
// an operator keeps exactly the pairs whose combined value stays in
// [0, 9], which is precisely the intermediate-value constraint. A
// parenthesised node passes its child's counts up unchanged. The
// answer for an equation is sum_v cntL[v] * cntR[v] (mod 1e9+7);
// only additions and multiplications are involved, so working modulo
// 1e9+7 throughout is safe. Each combine costs 10x10, hence the total
// work is O(total length * 100).

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

struct Parser {
    string s;
    int pos = 0;
    using Cnt = array<long long, 10>;

    // Combine accumulated counts (left part) with the next operand's
    // counts under op, keeping only results inside [0, 9].
    static Cnt combine(const Cnt& L, const Cnt& R, char op) {
        Cnt res{};
        res.fill(0);
        for (int a = 0; a <= 9; ++a) if (L[a])
            for (int b = 0; b <= 9; ++b) if (R[b]) {
                int v;
                if (op == '+') v = a + b;
                else if (op == '-') v = a - b;
                else v = a * b;  // '*'
                if (0 <= v && v <= 9)
                    res[v] = (res[v] + L[a] * R[b]) % MOD;
            }
        return res;
    }

    Cnt parseExpr() {
        Cnt cur = parseTerm();
        while (pos < (int)s.size() && (s[pos] == '+' || s[pos] == '-')) {
            char op = s[pos++];
            Cnt nxt = parseTerm();
            cur = combine(cur, nxt, op);
        }
        return cur;
    }

    Cnt parseTerm() {
        Cnt cur = parseFactor();
        while (pos < (int)s.size() && s[pos] == '*') {
            ++pos;
            Cnt nxt = parseFactor();
            cur = combine(cur, nxt, '*');
        }
        return cur;
    }

    Cnt parseFactor() {
        Cnt c{};
        c.fill(0);
        if (s[pos] == '(') {
            ++pos;                 // '('
            c = parseExpr();
            ++pos;                 // ')'
        } else if (s[pos] == '?') {
            ++pos;
            c.fill(1);
        } else {                   // digit
            c[s[pos] - '0'] = 1;
            ++pos;
        }
        return c;
    }
};

long long solveOne(const string& eq) {
    size_t eqPos = eq.find('=');
    Parser pl{eq.substr(0, eqPos), 0};
    Parser pr{eq.substr(eqPos + 1), 0};
    auto L = pl.parseExpr();
    auto R = pr.parseExpr();
    long long ans = 0;
    for (int v = 0; v <= 9; ++v) ans = (ans + L[v] * R[v]) % MOD;
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    for (int i = 0; i < N; ++i) {
        string eq;
        cin >> eq;
        cout << solveOne(eq) << '\n';
    }
    return 0;
}
