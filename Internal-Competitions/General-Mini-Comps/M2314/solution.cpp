#include <bits/stdc++.h>
using namespace std;

// M2314 Ambiguous K-Centesimal System (comparison version).
// In base K (10 <= K <= 100) each digit is written in decimal with
// no leading zero, so a written string can be segmented into
// digits (chunks of length 1, or length 2 with no leading zero and
// value < K) in many ways. Output ">" if X exceeds Y under every
// pair of valid segmentations, "<" if X is below Y under every
// pair, and "?" otherwise.
//
// A value with more digits is strictly larger (the leading digit
// is >= 1 and every digit is < K), and among equal digit counts
// the numeric order is the lexicographic order of the digit
// sequence. Hence:
//   max value of S: the all-single-chunk segmentation (most
//     digits, and it is the only one with that many digits);
//   min value of S: fewest digits, i.e. the maximum number of
//     2-chunks (a suffix DP), and among those the
//     lexicographically smallest digit sequence, built greedily:
//     take a single chunk whenever the suffix can still achieve
//     the maximum chunk count, because a 2-chunk digit is >= 10
//     while a single digit is <= 9.
// Then ">" iff min(X) > max(Y) and "<" iff max(X) < min(Y),
// comparing digit sequences by (length, lexicographic).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int K;
    string X, Y;
    if (!(cin >> K)) return 0;
    cin >> X >> Y;

    auto pairValid = [&](const string &S, int i) {
        // Is the chunk S[i..i+1] a valid digit?
        if (S[i] == '0') return false;
        return (S[i] - '0') * 10 + (S[i + 1] - '0') < K;
    };

    // Digit sequence of the minimum value of S.
    auto minSeg = [&](const string &S) {
        int n = (int)S.size();
        vector<int> f(n + 2, 0); // f[i] = max # of 2-chunks in S[i..]
        for (int i = n - 1; i >= 0; i--) {
            int best = f[i + 1];
            if (i + 1 < n && pairValid(S, i)) best = max(best, 1 + f[i + 2]);
            f[i] = best;
        }
        vector<int> digs;
        digs.reserve(n);
        int i = 0;
        while (i < n) {
            if (f[i + 1] == f[i]) { // a single chunk keeps the max count
                digs.push_back(S[i] - '0');
                i += 1;
            } else { // forced to take the pair
                digs.push_back((S[i] - '0') * 10 + (S[i + 1] - '0'));
                i += 2;
            }
        }
        return digs;
    };

    // Digit sequence of the maximum value of S: every char alone.
    auto maxSeg = [&](const string &S) {
        vector<int> digs;
        digs.reserve(S.size());
        for (char c : S) digs.push_back(c - '0');
        return digs;
    };

    // Compare by (digit count, lexicographic): -1, 0 or +1.
    auto cmp = [&](const vector<int> &A, const vector<int> &B) {
        if (A.size() != B.size()) return A.size() < B.size() ? -1 : 1;
        for (size_t i = 0; i < A.size(); i++)
            if (A[i] != B[i]) return A[i] < B[i] ? -1 : 1;
        return 0;
    };

    vector<int> minX = minSeg(X), maxX = maxSeg(X);
    vector<int> minY = minSeg(Y), maxY = maxSeg(Y);
    if (cmp(minX, maxY) > 0)
        cout << ">\n";
    else if (cmp(maxX, minY) < 0)
        cout << "<\n";
    else
        cout << "?\n";
    return 0;
}
