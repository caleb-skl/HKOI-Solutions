// M1711 Word Puzzle
// For each of the 8 directions, walk every line parallel to that
// direction and run KMP for S along it, marking the start cell of
// every match.  O(N * M) per direction.  Output format follows the
// samples: first the count, then "i j" per line (the statement text
// mentions parentheses, the samples print bare coordinates).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    string S;
    cin >> S;
    vector<string> G(N);
    for (int i = 0; i < N; i++) cin >> G[i];
    int L = (int)S.size();
    vector<int> pi(L, 0);
    for (int i = 1; i < L; i++) {
        int j = pi[i - 1];
        while (j > 0 && S[i] != S[j]) j = pi[j - 1];
        if (S[i] == S[j]) j++;
        pi[i] = j;
    }
    vector<vector<char>> found(N, vector<char>(M, 0));
    const int DIRS[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1},
                            {0, 1},   {1, -1}, {1, 0},  {1, 1}};
    vector<pair<short, short>> line;
    for (auto& d : DIRS) {
        int dx = d[0], dy = d[1];
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                int pi_ = i - dx, pj = j - dy;
                if (pi_ >= 0 && pi_ < N && pj >= 0 && pj < M) continue; // not a line start
                line.clear();
                int x = i, y = j;
                while (x >= 0 && x < N && y >= 0 && y < M) {
                    line.push_back({(short)x, (short)y});
                    x += dx; y += dy;
                }
                int state = 0;
                for (size_t t = 0; t < line.size(); t++) {
                    char ch = G[line[t].first][line[t].second];
                    while (state > 0 && ch != S[state]) state = pi[state - 1];
                    if (ch == S[state]) state++;
                    if (state == L) {
                        auto st = line[t - L + 1];
                        found[st.first][st.second] = 1;
                        state = pi[state - 1];
                    }
                }
            }
        }
    }
    long long cnt = 0;
    string out;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            if (found[i][j]) {
                cnt++;
                out += to_string(i + 1) + " " + to_string(j + 1) + "\n";
            }
    cout << cnt << "\n" << out;
    return 0;
}
