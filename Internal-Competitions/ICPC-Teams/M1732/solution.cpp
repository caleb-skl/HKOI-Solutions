// M1732 Mary Goes Around Peter
// Peter, standing strictly inside the simple cycle, turns
// exactly once as Mary completes a round, in the direction of
// the cycle's orientation (the winding number of the cycle
// around any interior point has the same sign). The shoelace
// signed area of the vertex polygon gives that sign: negative
// (with x east, y north) means clockwise, positive means
// anticlockwise.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int L;
    string s;
    if (!(cin >> L)) return 0;
    cin >> s;
    long long x = 0, y = 0, area2 = 0;
    for (char c : s) {
        long long nx = x, ny = y;
        if (c == 'N') ny++;
        else if (c == 'S') ny--;
        else if (c == 'E') nx++;
        else if (c == 'W') nx--;
        area2 += x * ny - nx * y;
        x = nx; y = ny;
    }
    cout << (area2 < 0 ? "clockwise\n" : "anticlockwise\n");
    return 0;
}
