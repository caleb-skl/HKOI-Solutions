// M26CF Fingertip Mahjong
// Direct simulation of the process. Each board is kept as nine
// columns of four tiles (top first). A round for the current
// player:
//   * find the smallest column of their own board that is not
//     entirely their target tile (if there is none, they pass);
//   * remove that column's bottom tile -- it is the first removed
//     tile of the round;
//   * repeatedly insert the current tile at the top of its home
//     column (a 萬 tile of rank x belongs to Alice's column x, a
//     筒 tile of rank x to Bob's column x). Inserting into the
//     unique three-tile column refills it and ends the round;
//     inserting into a full column pushes its bottom tile out,
//     which becomes the next current tile and the next removed
//     tile of the round.
// Tiles are compared as whole UTF-8 tokens, never byte by byte.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const vector<string> numeral = {"一", "二", "三", "四", "五",
                                    "六", "七", "八", "九"};
    unordered_map<string, int> rankOf;
    for (int i = 0; i < 9; i++) rankOf[numeral[i]] = i; // 0-based

    auto targetTile = [&](int board, int col) {
        return numeral[col] + (board == 0 ? "萬" : "筒");
    };
    // home of a tile: {board, column}
    auto homeOf = [&](const string &tile) {
        string num = tile.substr(0, 3);
        string suit = tile.substr(3, 3);
        int board = (suit == "萬") ? 0 : 1;
        return pair<int, int>{board, rankOf[num]};
    };

    // cols[board][col] = tiles top-first
    vector<string> cols[2][9];
    for (int b = 0; b < 2; b++) {
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 9; c++) {
                string tok;
                if (!(cin >> tok)) return 0;
                if ((int)cols[b][c].size() < r + 1) cols[b][c].resize(4);
                cols[b][c][r] = tok;
            }
        }
    }

    auto boardComplete = [&](int b) {
        for (int c = 0; c < 9; c++) {
            string tgt = targetTile(b, c);
            for (auto &tile : cols[b][c])
                if (tile != tgt) return false;
        }
        return true;
    };
    auto firstBadColumn = [&](int b) {
        for (int c = 0; c < 9; c++) {
            string tgt = targetTile(b, c);
            bool ok = true;
            for (auto &tile : cols[b][c])
                if (tile != tgt) { ok = false; break; }
            if (!ok) return c;
        }
        return -1;
    };

    vector<string> removed;
    long long rounds = 0;
    int player = 0; // Alice first
    const long long ROUND_CAP = 100000000LL;
    while (!(boardComplete(0) && boardComplete(1))) {
        if (++rounds > ROUND_CAP) break; // safety net; never expected
        int k = firstBadColumn(player);
        if (k >= 0) {
            auto &src = cols[player][k];
            string cur = src.back();
            src.pop_back(); // src now holds 3 tiles
            removed.push_back(cur);
            while (true) {
                auto [db, dc] = homeOf(cur);
                auto &dest = cols[db][dc];
                dest.insert(dest.begin(), cur);
                if ((int)dest.size() == 4) break; // refilled the short column
                // dest was full: its old bottom tile is pushed out
                cur = dest.back();
                dest.pop_back();
                removed.push_back(cur);
            }
        }
        // k < 0: the player passes; the round still counts.
        player ^= 1;
    }
    cout << rounds << "\n" << removed.size() << "\n";
    for (size_t i = 0; i < removed.size(); i++) {
        if (i) cout << ' ';
        cout << removed[i];
    }
    if (!removed.empty()) cout << "\n";
    return 0;
}
