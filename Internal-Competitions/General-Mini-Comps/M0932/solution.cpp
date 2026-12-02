// M0932 String Rotation
// Find every K with 1 <= K < |S| such that rotating S left by K
// gives T: the occurrences of T in S + S at positions 1..|S|-1,
// found with KMP.  If |S| != |T| or there is no such K, print -1.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S, T;
    if (!getline(cin, S)) return 0;
    getline(cin, T);
    int n = (int)S.size();
    if ((int)T.size() != n || n == 0) {
        cout << -1 << "\n";
        return 0;
    }
    // KMP: search T in S+S
    string SS = S + S;
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && T[i] != T[j]) j = pi[j - 1];
        if (T[i] == T[j]) j++;
        pi[i] = j;
    }
    vector<int> ans;
    int j = 0;
    for (int i = 0; i < 2 * n - 1; i++) {
        while (j > 0 && SS[i] != T[j]) j = pi[j - 1];
        if (SS[i] == T[j]) j++;
        if (j == n) {
            int pos = i - n + 1;
            if (pos >= 1 && pos < n) ans.push_back(pos);
            j = pi[j - 1];
        }
    }
    if (ans.empty()) {
        cout << -1 << "\n";
    } else {
        for (int k : ans) cout << k << "\n";
    }
    return 0;
}
