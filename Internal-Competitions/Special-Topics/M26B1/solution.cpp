// M26B1 Coins
// Function task with two procedures. Let s(b) be the XOR of
// the indices i with b[i] = 1 (indices are < 64, so s < 64).
// Flipping coin j toggles s by j: s becomes s XOR j. So
// coin_flips flips the single coin j = s(b) XOR c, after
// which the XOR of the tails positions is exactly c, and
// find_coin just recomputes that XOR. One flip always
// suffices (k >= 1 in every subtask); when s(b) == c it
// flips coin 0, which leaves the XOR unchanged.
#include <bits/stdc++.h>
using namespace std;

vector<int> coin_flips(vector<int> b, int c) {
    int s = 0;
    for (int i = 0; i < (int)b.size(); i++) if (b[i] == 1) s ^= i;
    return { s ^ c };
}

int find_coin(vector<int> b) {
    int s = 0;
    for (int i = 0; i < (int)b.size(); i++) if (b[i] == 1) s ^= i;
    return s;
}
