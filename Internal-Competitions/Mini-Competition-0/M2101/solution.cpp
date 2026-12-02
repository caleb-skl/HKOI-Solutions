// M2101 Social Distancing and Exam
// Tile the N x M grid with K congruent areas.  Equal shapes
// have equal area, so K | N*M is necessary, with tile size
// s = NM/K.  It is also sufficient with rectangles: let
// g = gcd(s, M) and h = s/g.  Then g | M by definition, and
// h | N because s | NM and gcd(h, M/g) = 1.  So h x g
// rectangle blocks tile the grid, exactly K of them.
// Letters: block (br, bc) gets letter (br mod 2)*13 +
// (bc mod 13); edge-neighbour blocks always differ, and
// even diagonal blocks differ, so adjacent cells of
// different areas never share a letter.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, M, K;
    if (!(cin >> N >> M >> K)) return 0;
    __int128 total = (__int128)N * M;
    if (total % K != 0) {
        cout << "Impossible\n";
        return 0;
    }
    long long s = (long long)(total / K);
    long long g = std::gcd(s, M);
    long long h = s / g;
    cout << "Possible\n";
    string row;
    row.reserve((size_t)M);
    for (long long i = 0; i < N; i++) {
        long long br = i / h;
        row.clear();
        for (long long j = 0; j < M; j++) {
            long long bc = j / g;
            int letter = (int)((br % 2) * 13 + (bc % 13));
            row.push_back(char('A' + letter));
        }
        cout << row << "\n";
    }
    return 0;
}
