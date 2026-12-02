// M1603 Valentine Kisses
// A kiss is ">" followed by one or more "3"s followed by
// "<", contributing the number of "3"s.  Scan each line
// left to right, non-overlapping.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string line;
    getline(cin, line);
    long long total = 0;
    for (int i = 0; i < N; i++) {
        getline(cin, line);
        for (size_t j = 0; j < line.size(); j++) {
            if (line[j] != '>') continue;
            size_t k = j + 1;
            while (k < line.size() && line[k] == '3') k++;
            if (k > j + 1 && k < line.size() && line[k] == '<') {
                total += (long long)(k - j - 1);
                j = k;
            }
        }
    }
    cout << total << "\n";
    return 0;
}
