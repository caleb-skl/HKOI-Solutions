// M0613 Mahjong
// One suit, ranks 1..9, 12 copies of each (108 pieces).  A
// winning 14 is four sets (pong = three of a kind, chow =
// three consecutive) plus a pair.  For every tile that could
// be discarded from the 14, find the ranks whose draw would
// complete the remaining 13 to a win; the score of a discard
// is the total number of copies of those ranks still in the
// draw queue (12 - in hand - already discarded, the same for
// every rank because the discarded tile comes from the hand).
// Discard the highest-scoring tile, smallest on a tie, and
// print it followed by the sorted winning ranks.
#include <bits/stdc++.h>
using namespace std;

static bool setsOk(array<int, 10> c) {
    for (int i = 1; i <= 7; i++) {
        int k = ((c[i] % 3) + 3) % 3;
        c[i] = 0;
        c[i + 1] -= k;
        c[i + 2] -= k;
        if (c[i + 1] < 0 || c[i + 2] < 0) return false;
    }
    return c[8] % 3 == 0 && c[9] % 3 == 0;
}

static bool isWin(array<int, 10> c) {
    for (int p = 1; p <= 9; p++) {
        if (c[p] >= 2) {
            array<int, 10> d = c;
            d[p] -= 2;
            if (setsOk(d)) return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string hand, disc;
    if (!getline(cin, hand)) return 0;
    getline(cin, disc);
    array<int, 10> hc{}, dc{};
    for (char ch : hand) if (ch >= '1' && ch <= '9') hc[ch - '0']++;
    for (char ch : disc) if (ch >= '1' && ch <= '9') dc[ch - '0']++;
    array<int, 10> rem{};
    for (int r = 1; r <= 9; r++) rem[r] = 12 - hc[r] - dc[r];
    int bestD = -1, bestScore = -1;
    string bestList;
    for (int d = 1; d <= 9; d++) {
        if (hc[d] == 0) continue;
        array<int, 10> h13 = hc;
        h13[d]--;
        string wins;
        int score = 0;
        for (int r = 1; r <= 9; r++) {
            if (rem[r] <= 0) continue;
            array<int, 10> h14 = h13;
            h14[r]++;
            if (isWin(h14)) {
                wins += char('0' + r);
                score += rem[r];
            }
        }
        if (score > bestScore) {
            bestScore = score;
            bestD = d;
            bestList = wins;
        }
    }
    cout << bestD << "\n" << bestList << "\n";
    return 0;
}
