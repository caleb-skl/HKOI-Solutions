// M1522 Gyeolhap
// Pieces are vectors of F_3^3 (shape, colour, background). Three distinct
// pieces form a Hap iff their coordinates sum to 0 mod 3 in every
// attribute (all equal or all different). The number of Haps in a board
// does not depend on the positions, only on the 9-piece set; and
// translating every piece by a fixed vector of F_3^3 preserves Haps, so
// one template set per achievable Hap count serves for every fixed
// top-left piece. Templates below were found by enumerating all
// C(27,9) = 4,686,825 nine-piece subsets offline: the achievable counts
// are exactly {0, 1, 2, 3, 4, 5, 6, 8, 12} (7, 9, 10, 11 are impossible
// for every board, matching sample 2's -1 for N = 7).
#include <bits/stdc++.h>
using namespace std;

// piece index = shape + 3*colour + 9*background, digits in {0,1,2}
static const char* SHAPE = "CTS";   // circle, triangle, square
static const char* COLOUR = "RYB";  // red, yellow, blue
static const char* BG = "BGW";      // black, grey, white

static string codeOf(int p) {
    string s;
    s += SHAPE[p % 3];
    s += COLOUR[(p / 3) % 3];
    s += BG[(p / 9) % 3];
    return s;
}
static int pieceOf(const string& s) {
    auto idx = [](const char* set, char c) {
        for (int i = 0; i < 3; i++) if (set[i] == c) return i;
        return -1;
    };
    return idx(SHAPE, s[0]) + 3 * idx(COLOUR, s[1]) + 9 * idx(BG, s[2]);
}
static int addMod(int p, int sh) { // digitwise addition in F_3^3
    int r = 0, mul = 1;
    for (int k = 0; k < 3; k++) {
        int d = ((p / mul) % 3 + (sh / mul) % 3) % 3;
        r += d * mul; mul *= 3;
    }
    return r;
}
static int subMod(int p, int q) { // digitwise p - q in F_3^3
    int r = 0, mul = 1;
    for (int k = 0; k < 3; k++) {
        int d = ((p / mul) % 3 - (q / mul) % 3 + 3) % 3;
        r += d * mul; mul *= 3;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // templates[count] = 9 piece indices; first element is the corner piece
    static const map<int, array<int, 9>> TPL = {
        {0,  {1, 3, 5, 7, 9, 10, 12, 13, 18}},
        {1,  {0, 1, 2, 3, 4, 9, 10, 12, 13}},
        {2,  {0, 1, 2, 3, 4, 5, 9, 10, 12}},
        {3,  {0, 1, 2, 3, 4, 5, 9, 10, 11}},
        {4,  {0, 1, 2, 3, 4, 6, 9, 10, 11}},
        {5,  {0, 1, 2, 3, 4, 5, 6, 9, 10}},
        {6,  {0, 1, 2, 3, 4, 5, 6, 9, 18}},
        {8,  {0, 1, 2, 3, 4, 5, 6, 7, 9}},
        {12, {0, 1, 2, 3, 4, 5, 6, 7, 8}},
    };
    int N;
    string corner;
    if (!(cin >> N)) return 0;
    cin >> corner;
    auto it = TPL.find(N);
    if (it == TPL.end()) {
        cout << -1 << "\n";
        return 0;
    }
    int target = pieceOf(corner);
    int shift = subMod(target, it->second[0]);
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (col) cout << ' ';
            cout << codeOf(addMod(it->second[row * 3 + col], shift));
        }
        cout << "\n";
    }
    return 0;
}
