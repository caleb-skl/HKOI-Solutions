// M0924 Time Crisis
// Swap two digits of N exactly K times, never producing a
// leading zero, and maximise the final number; print
// "Time to leave" if no sequence of exactly K valid swaps
// exists.  N <= 100000 has at most 6 digits, so a BFS over
// distinct digit strings by swap count (at most 720 states per
// level, K <= 10) is trivial.  A swap exchanges two distinct
// positions; swapping two equal digits still counts as a swap
// (the statement does not address it, but Sample 2 rules out
// swapping a digit with itself: "10" with K = 2 must be
// impossible, and its only positional swap leads to "01").
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int K;
    if (!(cin >> s >> K)) return 0;
    int L = (int)s.size();
    set<string> cur{s}, nxt;
    for (int step = 0; step < K; step++) {
        nxt.clear();
        for (const string& str : cur) {
            for (int i = 0; i < L; i++) {
                for (int j = i + 1; j < L; j++) {
                    string t = str;
                    swap(t[i], t[j]);
                    if (t[0] != '0') nxt.insert(t);
                }
            }
        }
        cur.swap(nxt);
        if (cur.empty()) break;
    }
    if (cur.empty()) {
        cout << "Time to leave\n";
    } else {
        cout << *cur.rbegin() << "\n"; // same length: lexicographic max = numeric max
    }
    return 0;
}
