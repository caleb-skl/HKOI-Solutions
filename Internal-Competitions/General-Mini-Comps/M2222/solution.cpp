// M2222 Range Mode Query
//
// Operations on an N x M grid (N, M up to 1e5, so no grid array):
//   1 R C K A : add K copies of value A to cell (R, C); a cell may
//               accumulate several batches of different values.
//   2 R W X Y : mode of all integers in row W, columns X..Y
//   2 C W X Y : mode of all integers in column W, rows X..Y
// The mode is the value with the largest total count (ties go to the
// smallest value; an empty range answers -1), and after answering, all
// integers in the range are removed.
//
// Key observation: every batch ever placed is removed at most once, so
// all work can be charged to insertions and removals. We keep:
//   cells : hash map from cell key to (value -> total count) batches
//   rows  : row index    -> ordered map (column -> cell key)
//   cols  : column index -> ordered map (row    -> cell key)
// holding only non-empty cells. A type-2 query walks exactly the
// non-empty cells inside its segment (lower_bound to the first index
// >= X, advance while <= Y), accumulates their batch counts in a
// temporary hash map, picks the mode, then erases those cells from
// both ordered maps and from the cell store. Each cell entry is
// created once and processed by exactly one query, so the total cost
// is O((Q + cells touched) log Q) plus work proportional to the number
// of batches actually removed. Counts need int64: one cell can hold
// up to 1e5 batches of 1e9 copies each.
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Fast scanner: all numbers are non-negative; type-2 lines carry one
// letter token ('R' or 'C') after the leading 2.
struct Scanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx, size;
    Scanner() : idx(0), size(0) {}
    inline char getChar() {
        if (idx >= size) {
            size = fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
    // Next non-negative integer; returns false at end of input.
    bool nextInt(int &out) {
        char c;
        do {
            c = getChar();
            if (!c) return false;
        } while (c < '0' || c > '9');
        int v = 0;
        while (c >= '0' && c <= '9') {
            v = v * 10 + (c - '0');
            c = getChar();
        }
        out = v;
        return true;
    }
    // Next letter token (skips everything that is not a letter).
    bool nextLetter(char &out) {
        char c;
        do {
            c = getChar();
            if (!c) return false;
        } while (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')));
        out = c;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Scanner sc;
    int N, M, Q;
    if (!sc.nextInt(N)) return 0;
    sc.nextInt(M);
    sc.nextInt(Q);

    unordered_map<ll, unordered_map<int, ll>> cells;
    cells.reserve(Q * 2);
    unordered_map<int, map<int, ll>> rows, cols;
    rows.reserve(Q * 2);
    cols.reserve(Q * 2);

    auto cellKey = [&](int r, int c) -> ll {
        return (ll)r << 32 | (unsigned int)c;
    };

    string out;
    out.reserve(Q * 4);

    for (int q = 0; q < Q; q++) {
        int type;
        sc.nextInt(type);
        if (type == 1) {
            int R, C, K, A;
            sc.nextInt(R);
            sc.nextInt(C);
            sc.nextInt(K);
            sc.nextInt(A);
            ll key = cellKey(R, C);
            auto it = cells.find(key);
            if (it == cells.end()) {
                it = cells.emplace(key, unordered_map<int, ll>()).first;
                rows[R][C] = key;
                cols[C][R] = key;
            }
            it->second[A] += K;
        } else {
            char V;
            int W, X, Y;
            sc.nextLetter(V);
            sc.nextInt(W);
            sc.nextInt(X);
            sc.nextInt(Y);
            // The ordered map along the queried line, and the map of
            // the perpendicular structure used for cross-erasure.
            unordered_map<int, map<int, ll>> &line = (V == 'R') ? rows : cols;
            unordered_map<int, map<int, ll>> &cross = (V == 'R') ? cols : rows;
            unordered_map<int, ll> acc;
            auto lit = line.find(W);
            if (lit != line.end()) {
                map<int, ll> &seg = lit->second;
                auto it = seg.lower_bound(X);
                while (it != seg.end() && it->first <= Y) {
                    int along = it->first;      // column (row query) or row (col query)
                    ll key = it->second;
                    auto cit = cells.find(key);
                    if (cit != cells.end()) {
                        for (const auto &kv : cit->second)
                            acc[kv.first] += kv.second;
                        cells.erase(cit);
                    }
                    // Erase the same cell from the perpendicular map:
                    // for a row query the cross map is cols[along],
                    // indexed by row W; for a column query it is
                    // rows[along], indexed by column W. Either way the
                    // cross index is `along` and the inner key is W.
                    auto xit = cross.find(along);
                    if (xit != cross.end()) {
                        xit->second.erase(W);
                        if (xit->second.empty()) cross.erase(xit);
                    }
                    it = seg.erase(it);  // returns iterator to next (C++17)
                }
                if (seg.empty()) line.erase(lit);
            }
            if (acc.empty()) {
                out += "-1\n";
            } else {
                int bestVal = INT_MAX;
                ll bestCnt = -1;
                for (const auto &kv : acc) {
                    if (kv.second > bestCnt ||
                        (kv.second == bestCnt && kv.first < bestVal)) {
                        bestCnt = kv.second;
                        bestVal = kv.first;
                    }
                }
                out += to_string(bestVal);
                out += '\n';
            }
        }
    }
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
