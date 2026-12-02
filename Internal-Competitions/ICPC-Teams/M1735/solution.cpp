// M1735 Fibonacci Word II
// The infinite Fibonacci word is the fixed point of the
// morphism h(0) = 01, h(1) = 0. Its block parsing is unique
// (every 1 closes a 01 block), so a string w is a factor iff
// its preimage under the parsing is again a factor: a leading
// 1 is the tail of a 01 block begun before w and contributes
// a leading 0 to the preimage; the rest tiles into blocks
// 01 (-> 0) and 0 (-> 1); a trailing 0 may be either a
// complete 0 block or the first half of a 01 block, giving
// two preimages to try. Factors of length <= 2 are 0, 1, 00,
// 01, 10 (never 11), and 000 never occurs; the recursion
// strictly shortens the string, so it terminates.
#include <bits/stdc++.h>
using namespace std;

bool isFactor(const string& w) {
    string s = w;
    while (true) {
        int n = (int)s.size();
        if (n == 0) return true;
        if (n == 1) return true;                    // 0 and 1 both occur
        if (n == 2) return s != "11";               // 00, 01, 10 occur
        if (s.find("11") != string::npos) return false;
        if (s.find("000") != string::npos) return false;
        int start = (s[0] == '1') ? 1 : 0;          // leading 1 = tail of a 01 block
        string u;
        if (start == 1) u.push_back('0');           // that block's preimage symbol
        bool ok = true;
        int i = start;
        bool tailAmbiguous = false;
        for (; i < n; ) {
            if (s[i] == '1') { ok = false; break; } // a block cannot start with 1
            if (i + 1 < n && s[i + 1] == '1') { u.push_back('0'); i += 2; }
            else if (i + 1 == n) { u.push_back('1'); tailAmbiguous = true; i += 1; }
            else { u.push_back('1'); i += 1; }
        }
        if (!ok) return false;
        if (tailAmbiguous) {
            string u2 = u;
            u2.back() = '0';                        // trailing 0 = first half of 01
            if (isFactor(u2)) return true;
        }
        s = u;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    for (int c = 0; c < 5 && (cin >> line); c++) {
        cout << (isFactor(line) ? "YES\n" : "NO\n");
    }
    return 0;
}
