#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string word;
    int position;
    char replacement;
    if (!(cin >> word)) return 0;
    cin >> position;
    cin >> replacement;
    word[position - 1] = replacement;
    cout << word << "\n";
    return 0;
}
