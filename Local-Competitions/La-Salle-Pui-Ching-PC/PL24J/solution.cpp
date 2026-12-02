#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    long long M = N;
    while (true) {
        if (M <= 4) {
            cout << 1 << "\n";
            return 0;
        }
        // First round of the single-holder game: the two knives
        // separate; state = (alive Mc, middle arc p, safe arc q).
        long long Mc = M - 2, p = M - 5, q = 1;
        bool merged = false;
        while (true) {
            long long j = p / 4; // whole rounds eating the middle arc
            Mc -= 2 * j;
            q += 2 * j;
            p -= 4 * j;
            if (p == 0) { // holders kill each other; knives lost
                cout << Mc - 2 << "\n";
                return 0;
            }
            if (p == 1) { // both knives kill the middle soldier; holders swap knives
                Mc = Mc - 1;
                p = q;
                q = 0;
                continue;
            }
            if (p == 2) { // both middles die; holders swap knives
                Mc = Mc - 2;
                p = q;
                q = 0;
                continue;
            }
            // p == 3: both knives land on the middle soldier -> a
            // fresh single-holder game on Mc - 2 soldiers.
            M = Mc - 2;
            merged = true;
            break;
        }
        if (merged) continue;
    }
}
