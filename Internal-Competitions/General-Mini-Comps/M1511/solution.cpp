// M1511 Wifi Security
// Model (pinned down by the two samples): the input A is the original
// password P after rank substitution, and B is the frequency order of P
// (letters of P sorted by count descending, ties alphabetical).
// Let G be the frequency order of A. The substitution maps the letter of
// rank r in B to the letter of rank r in G, so P is forced:
// P[i] = B[rank of A[i] in G]. The candidate is valid iff the frequency
// order of the reconstructed P is exactly B (and |B| = #distinct(A)).
#include <bits/stdc++.h>
using namespace std;

static string freqOrder(const string& s) {
    int cnt[26] = {};
    for (char c : s) cnt[c - 'a']++;
    vector<int> letters;
    for (int i = 0; i < 26; i++) if (cnt[i] > 0) letters.push_back(i);
    sort(letters.begin(), letters.end(), [&](int x, int y) {
        if (cnt[x] != cnt[y]) return cnt[x] > cnt[y];
        return x < y;
    });
    string out;
    for (int x : letters) out.push_back(char('a' + x));
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string A, B;
    if (!getline(cin, A)) return 0;
    getline(cin, B);
    auto trim = [](string s) {
        while (!s.empty() && (s.back() == '\r' || s.back() == ' ' || s.back() == '\t')) s.pop_back();
        return s;
    };
    A = trim(A);
    B = trim(B);
    string G = freqOrder(A);
    bool ok = true;
    if (B.size() != G.size()) ok = false;
    {
        int seen[26] = {};
        for (char c : B) {
            if (c < 'a' || c > 'z' || seen[c - 'a']) ok = false;
            seen[c - 'a'] = 1;
        }
    }
    string P;
    if (ok) {
        int rankInG[26];
        for (int i = 0; i < (int)G.size(); i++) rankInG[G[i] - 'a'] = i;
        P.resize(A.size());
        for (size_t i = 0; i < A.size(); i++) P[i] = B[rankInG[A[i] - 'a']];
        if (freqOrder(P) != B) ok = false;
    }
    cout << (ok ? P : string("Impossible")) << "\n";
    return 0;
}
