#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string Xs, Ys;
    int K;
    if (!(cin >> Xs)) return 0;
    cin >> Ys >> K;
    map<string, int> id = {{"EKIMAE", 0}, {"JR", 1}, {"MAGNET", 2}, {"QFRONT", 3}};
    const char *names[4] = {"EKIMAE", "JR", "MAGNET", "QFRONT"};
    int X = id[Xs], Y = id[Ys];
    auto forbidden = [&](int u, int v) {
        return (u == 0 && v == 2) || (u == 2 && v == 0);
    };
    vector<array<int, 4>> par(K + 1);
    vector<array<char, 4>> reach(K + 1);
    for (int s = 0; s <= K; s++) {
        par[s].fill(-1);
        reach[s].fill(0);
    }
    reach[0][X] = 1;
    for (int s = 1; s <= K; s++) {
        for (int v = 0; v < 4; v++)
            if (reach[s - 1][v])
                for (int u = 0; u < 4; u++)
                    if (u != v && !forbidden(v, u) && !reach[s][u]) {
                        reach[s][u] = 1;
                        par[s][u] = v;
                    }
    }
    if (!reach[K][Y]) {
        cout << "Impossible\n";
        return 0;
    }
    vector<int> seq(K + 1);
    seq[K] = Y;
    for (int s = K; s >= 1; s--) seq[s - 1] = par[s][seq[s]];
    for (int s = 1; s <= K; s++) cout << names[seq[s]] << "\n";
    return 0;
}
