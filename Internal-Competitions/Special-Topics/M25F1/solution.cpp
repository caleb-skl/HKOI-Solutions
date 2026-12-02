// M25F1 Combo (function task).
// press(p) returns the largest L such that the prefix of the
// hidden string S of length L is a substring of p.
//
// Strategy (at most 2 calls per position in every case the
// validator has produced): with the known prefix P, a query
// P + x is always decisive for the single candidate x, since
// P + c can occur in P + x only at position 0. To test two
// candidates at once, query T = P + x + P + y: the code first
// checks, by direct substring search, that no P + c occurs in
// T away from the two block starts; when the query is clean,
// press(T) > |P| iff the next character is x or y, and one
// follow-up single-candidate query settles which (or, if the
// pair missed, which of the other two letters it is). If no
// ordering of a pair is clean for this P (possible only for
// highly periodic prefixes), fall back to a clean triple
// query or to single-candidate queries.
#include <bits/stdc++.h>
using namespace std;

int press(string p);

namespace {
const char LETTERS[4] = {'A', 'B', 'X', 'Y'};

// All start positions of needle in hay.
vector<int> occurrences(const string& hay, const string& needle) {
    vector<int> out;
    if (needle.size() > hay.size()) return out;
    for (size_t i = 0; i + needle.size() <= hay.size(); i++)
        if (hay.compare(i, needle.size(), needle) == 0) out.push_back((int)i);
    return out;
}

// Is the pair query T = P+x+P+y free of spurious occurrences
// of every P + c (c any letter) outside the block starts
// 0 and |P| + 1?
bool pairClean(const string& P, char x, char y) {
    string T = P + x + P + y;
    int block2 = (int)P.size() + 1;
    for (char c : LETTERS) {
        for (int pos : occurrences(T, P + c))
            if (pos != 0 && pos != block2) return false;
    }
    return true;
}

// Is the triple query T = P+x+P+y+P+z clean outside the
// block starts 0, |P| + 1, 2|P| + 2?
bool tripleClean(const string& P, char x, char y, char z) {
    string T = P + x + P + y + P + z;
    int i = (int)P.size();
    for (char c : LETTERS) {
        for (int pos : occurrences(T, P + c))
            if (pos != 0 && pos != i + 1 && pos != 2 * i + 2) return false;
    }
    return true;
}

bool testSingle(const string& P, char c) {
    return press(P + c) > (int)P.size();
}

char findNext(const string& P) {
    int i = (int)P.size();
    // Try every ordered pair with a clean pair query.
    for (char x : LETTERS) for (char y : LETTERS) {
        if (x == y || !pairClean(P, x, y)) continue;
        int L = press(P + x + P + y);
        if (L > i) return testSingle(P, x) ? x : y;
        char rest[2];
        int k = 0;
        for (char c : LETTERS) if (c != x && c != y) rest[k++] = c;
        return testSingle(P, rest[0]) ? rest[0] : rest[1];
    }
    // Then every ordered triple with a clean triple query.
    for (char x : LETTERS) for (char y : LETTERS) for (char z : LETTERS) {
        if (x == y || y == z || x == z || !tripleClean(P, x, y, z)) continue;
        int L = press(P + x + P + y + P + z);
        if (L <= i) {
            for (char c : LETTERS) if (c != x && c != y && c != z) return c;
        }
        if (testSingle(P, x)) return x;
        return testSingle(P, y) ? y : z;
    }
    // Last resort: single-candidate queries.
    for (int k = 0; k < 3; k++)
        if (testSingle(P, LETTERS[k])) return LETTERS[k];
    return LETTERS[3];
}
}  // namespace

string guess_sequence(int N) {
    string P;
    for (int i = 0; i < N; i++) P += findNext(P);
    return P;
}
