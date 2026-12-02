// M1701 Hearts
// Small and large hearts each occupy a whole person
// (both hands).  Each extra-large heart takes two people
// (one hand each, at most one XL per person), whose
// remaining hands can make minis; leftover minis are
// packed two per fresh person.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A, B, C, D;
    if (!(cin >> A >> B >> C >> D)) return 0;
    long long people = (B + C) + 2 * D;
    long long rest = A - min(A, 2 * D);
    people += (rest + 1) / 2;
    cout << people << "\n";
    return 0;
}
