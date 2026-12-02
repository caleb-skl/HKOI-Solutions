// M1833 Detective J
// Five families, five pets, five houses in a row: only
// 5! * 5! = 14400 arrangements exist, while M can be up to
// 1e9 with repetitions. There are only 50 distinct instruction
// types (25 "owns", 25 "neighbours"), so dedupe the input into
// a constraint set, then count the arrangements satisfying
// every constraint by direct enumeration.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long M;
    if (!(cin >> M)) return 0;
    map<string,int> fam = {{"Chan",0},{"Lee",1},{"Cheung",2},{"Wong",3},{"Ho",4}};
    map<string,int> pet = {{"rat",0},{"cow",1},{"tiger",2},{"rabbit",3},{"dragon",4}};
    bool owns[5][5] = {};
    bool neigh[5][5] = {};
    string x, w1, w2, y;
    for (long long i = 0; i < M; i++) {
        cin >> x >> w1;
        if (w1 == "owns") {
            cin >> w2 >> y;  // "a" then pet name
            owns[fam[x]][pet[y]] = true;
        } else {             // "and"
            cin >> y >> w2 >> w2;  // pet name, "are", "neighbours"
            neigh[fam[x]][pet[y]] = true;
        }
    }
    // Enumerate: houseOf[family] permutation, petOf[family] permutation.
    array<int,5> house = {0,1,2,3,4};
    array<int,5> petOf = {0,1,2,3,4};
    long long ans = 0;
    sort(house.begin(), house.end());
    do {
        sort(petOf.begin(), petOf.end());
        do {
            int ownerOfPet[5];
            for (int f = 0; f < 5; f++) ownerOfPet[petOf[f]] = f;
            bool ok = true;
            for (int f = 0; f < 5 && ok; f++)
                for (int p = 0; p < 5; p++) {
                    if (owns[f][p] && petOf[f] != p) ok = false;
                    if (neigh[f][p] && abs(house[f] - house[ownerOfPet[p]]) != 1) ok = false;
                }
            if (ok) ans++;
        } while (next_permutation(petOf.begin(), petOf.end()));
    } while (next_permutation(house.begin(), house.end()));
    cout << ans << "\n";
    return 0;
}
