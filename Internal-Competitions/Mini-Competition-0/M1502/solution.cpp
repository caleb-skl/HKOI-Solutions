// M1502 Valentine Dinner
// Each Valentine's name is its original name with extra
// words inserted, original words in order, case possibly
// changed.  So match: the original's word sequence must
// be a subsequence of the Valentine's word sequence,
// compared case-insensitively.  The match is guaranteed
// unique.
#include <bits/stdc++.h>
using namespace std;

vector<string> words(const string& s) {
    vector<string> out;
    string cur;
    stringstream ss(s);
    while (ss >> cur) {
        for (char& ch : cur) ch = tolower((unsigned char)ch);
        out.push_back(cur);
    }
    return out;
}

bool isSubseq(const vector<string>& pat, const vector<string>& text) {
    size_t i = 0;
    for (const string& w : text) {
        if (i < pat.size() && pat[i] == w) i++;
    }
    return i == pat.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string line;
    getline(cin, line);
    vector<vector<string>> orig(N), val(N);
    for (int i = 0; i < N; i++) { getline(cin, line); orig[i] = words(line); }
    for (int i = 0; i < N; i++) { getline(cin, line); val[i] = words(line); }
    for (int v = 0; v < N; v++) {
        for (int o = 0; o < N; o++) {
            if (isSubseq(orig[o], val[v])) {
                cout << o + 1 << "\n";
                break;
            }
        }
    }
    return 0;
}
