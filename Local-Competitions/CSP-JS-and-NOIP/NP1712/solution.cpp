#include <bits/stdc++.h>
using namespace std;

// NP1712: simulate the loop structure of each program.
// A loop F i x y with symbolic n >> 100:
//   x = a, y = b (consts): a > b -> never entered (dead);
//                          else O(1) iterations (factor 0).
//   x = a, y = n:          O(n) iterations (factor 1).
//   x = n, y = b:          never entered (dead).
//   x = n, y = n:          exactly one iteration (factor 0).
// The program exponent is the max, over all nesting paths, of
// the sum of factors of non-dead loops; loops inside a dead
// loop contribute nothing. Syntax errors (unmatched F/E or a
// duplicated live variable) are checked everywhere, including
// inside dead bodies, and dominate.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("complexity.in", "r", stdin)) return 0;
    if (!freopen("complexity.out", "w", stdout)) return 0;
    int t;
    if (!(cin >> t)) return 0;
    for (int tc = 0; tc < t; tc++) {
        int L;
        string claimedStr;
        cin >> L >> claimedStr;
        int claimed = 0;
        if (claimedStr != "O(1)") {
            // O(n^w)
            claimed = stoi(claimedStr.substr(4, claimedStr.size() - 5));
        }
        struct Frame { char var; int factor; bool dead; };
        vector<Frame> st;
        bool err = false;
        int curExp = 0, maxExp = 0;
        for (int i = 0; i < L; i++) {
            char type;
            cin >> type;
            if (type == 'F') {
                char var;
                string xs, ys;
                cin >> var >> xs >> ys;
                for (auto &f : st) if (f.var == var) err = true;
                bool xn = (xs == "n"), yn = (ys == "n");
                int factor = 0;
                bool dead = false;
                if (!xn && !yn) {
                    if (stoi(xs) > stoi(ys)) dead = true;
                } else if (!xn && yn) {
                    factor = 1;
                } else if (xn && !yn) {
                    dead = true;
                } else {
                    factor = 0;  // n..n: one iteration
                }
                bool parentDead = !st.empty() && st.back().dead;
                bool effDead = dead || parentDead;
                if (!effDead) {
                    curExp += factor;
                    maxExp = max(maxExp, curExp);
                }
                st.push_back({var, effDead ? 0 : factor, effDead});
            } else {  // E
                if (st.empty()) {
                    err = true;
                } else {
                    curExp -= st.back().factor;
                    st.pop_back();
                }
            }
        }
        if (!st.empty()) err = true;
        if (err) cout << "ERR\n";
        else cout << (maxExp == claimed ? "Yes\n" : "No\n");
    }
    return 0;
}
