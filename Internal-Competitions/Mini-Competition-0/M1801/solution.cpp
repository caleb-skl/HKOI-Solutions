// M1801 Two-cube Calendar
// A digit d is showable on a cube if the cube has a face
// d, or a face 6 when d = 9, or a face 9 when d = 6.
// A two-digit number is formable iff its digits can be
// assigned to the two cubes in one of the two orders.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<vector<int>> cube(2, vector<int>(10, 0));
    for (int c = 0; c < 2; c++)
        for (int i = 0; i < 6; i++) {
            int d;
            cin >> d;
            cube[c][d] = 1;
        }
    auto can = [&](int c, int d) {
        if (cube[c][d]) return true;
        if (d == 6) return cube[c][9] == 1;
        if (d == 9) return cube[c][6] == 1;
        return false;
    };
    int Q;
    cin >> Q;
    for (int i = 0; i < Q; i++) {
        string t;
        cin >> t;
        int d1, d2;
        if (t.size() == 1) { d1 = 0; d2 = t[0] - '0'; }
        else { d1 = t[0] - '0'; d2 = t[1] - '0'; }
        bool ok = (can(0, d1) && can(1, d2)) || (can(1, d1) && can(0, d2));
        cout << (ok ? "Yes" : "No") << "\n";
    }
    return 0;
}
