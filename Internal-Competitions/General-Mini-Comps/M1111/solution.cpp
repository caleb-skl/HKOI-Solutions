// M1111 Smallest and Largest
// Rearrange the digits of the given positive integer (up to
// 10^500000, so it is read as text) into the largest possible
// number and the smallest possible number without leading zeroes.
// Largest: digits in descending order.  Smallest: the smallest
// non-zero digit first, then all the zeroes, then the remaining
// digits in ascending order.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    long long cnt[10] = {0};
    for (char ch : s) cnt[ch - '0']++;
    string largest;
    largest.reserve(s.size());
    for (int d = 9; d >= 0; d--) largest.append((size_t)cnt[d], char('0' + d));
    string smallest;
    smallest.reserve(s.size());
    int first = -1;
    for (int d = 1; d <= 9; d++) if (cnt[d] > 0) { first = d; break; }
    if (first == -1) {
        smallest = largest; // the number is 0 itself
    } else {
        smallest.push_back(char('0' + first));
        cnt[first]--;
        smallest.append((size_t)cnt[0], '0');
        for (int d = 1; d <= 9; d++) smallest.append((size_t)cnt[d], char('0' + d));
    }
    cout << largest << "\n" << smallest << "\n";
    return 0;
}
