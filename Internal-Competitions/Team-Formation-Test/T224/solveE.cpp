// Engine E: multi-colour maximal-rectangle greedy (histogram candidates).
// Usage: solveE <input> <output> <K> <areaThreshold>
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char** argv) {
    const char* inPath = argv[1];
    const char* outPath = argv[2];
    long long Klim = atoll(argv[3]);
    long long THRESH = atoll(argv[4]);
    ifstream in(inPath);
    int N, M; long long Kf;
    in >> N >> M >> Kf;
    string line; getline(in, line);
    vector<string> G(N);
    for (int r = 0; r < N; r++) getline(in, G[r]);
    // heights per colour per column
    vector<array<int, 256>> dummy; // unused
    static int hAll[256][3005];
    static unsigned char colColour[3005];
    memset(hAll, 0, sizeof(hAll));
    memset(colColour, '.', sizeof(colColour));
    struct Cand { int r1, c1, r2, c2; char col; };
    vector<Cand> cand;
    vector<int> st;
    vector<int> leftB(M), rightB(M);
    bool present[256];
    for (int r = 0; r < N; r++) {
        memset(present, 0, sizeof(present));
        for (int c = 0; c < M; c++) {
            unsigned char X = (unsigned char)G[r][c];
            present[X] = true;
            if (X == colColour[c]) hAll[X][c]++;
            else { hAll[colColour[c]][c] = 0; colColour[c] = X; hAll[X][c] = 1; }
        }
        for (int X = 0; X < 256; X++) {
            if (!present[X] || X == '.') continue;
            int c = 0;
            while (c < M) {
                if (hAll[X][c] == 0) { c++; continue; }
                int segL = c;
                while (c < M && hAll[X][c] > 0) c++;
                int segR = c - 1;
                st.clear();
                for (int i = segL; i <= segR; i++) {
                    while (!st.empty() && hAll[X][st.back()] >= hAll[X][i]) st.pop_back();
                    leftB[i] = st.empty() ? segL - 1 : st.back();
                    st.push_back(i);
                }
                st.clear();
                for (int i = segR; i >= segL; i--) {
                    while (!st.empty() && hAll[X][st.back()] >= hAll[X][i]) st.pop_back();
                    rightB[i] = st.empty() ? segR + 1 : st.back();
                    st.push_back(i);
                }
                for (int i = segL; i <= segR; i++) {
                    int hh = hAll[X][i];
                    int w = rightB[i] - leftB[i] - 1;
                    if ((long long)hh * w >= THRESH)
                        cand.push_back({r - hh + 1, leftB[i] + 1, r, rightB[i] - 1, (char)X});
                }
            }
        }
    }
    fprintf(stderr, "candidates: %zu\n", cand.size());
    sort(cand.begin(), cand.end(), [](const Cand& A, const Cand& B) {
        return (long long)(A.r2 - A.r1 + 1) * (A.c2 - A.c1 + 1) > (long long)(B.r2 - B.r1 + 1) * (B.c2 - B.c1 + 1);
    });
    vector<char> covered((size_t)N * M, 0);
    struct Op { int r1, c1, r2, c2; char col; };
    vector<Op> ops;
    for (auto& cd : cand) {
        if ((long long)ops.size() >= Klim) break;
        long long area = (long long)(cd.r2 - cd.r1 + 1) * (cd.c2 - cd.c1 + 1);
        long long gain = 0;
        for (int r = cd.r1; r <= cd.r2; r++) {
            const char* cov = &covered[(size_t)r * M];
            for (int c = cd.c1; c <= cd.c2; c++) if (!cov[c]) gain++;
        }
        if (gain * 4 < area) continue;
        for (int r = cd.r1; r <= cd.r2; r++)
            for (int c = cd.c1; c <= cd.c2; c++) covered[(size_t)r * M + c] = 1;
        ops.push_back({cd.r1, cd.c1, cd.r2, cd.c2, cd.col});
    }
    // exact score
    vector<char> fin((size_t)N * M, '.');
    for (auto& o : ops)
        for (int r = o.r1; r <= o.r2; r++)
            for (int c = o.c1; c <= o.c2; c++) fin[(size_t)r * M + c] = o.col;
    long long match = 0;
    for (int r = 0; r < N; r++)
        for (int c = 0; c < M; c++) if (fin[(size_t)r * M + c] == G[r][c]) match++;
    double p = (double)match / ((double)N * M);
    double score = 100.0 * (1.0 - sqrt(max(0.0, 1.0 - p * p)));
    ofstream out(outPath);
    out << ops.size() << "\n";
    for (auto& o : ops) out << o.r1 + 1 << ' ' << o.c1 + 1 << ' ' << o.r2 + 1 << ' ' << o.c2 + 1 << ' ' << o.col << "\n";
    printf("WROTE %s score=%.3f ops=%zu match=%lld/%lld\n", outPath, score, ops.size(), match, (long long)N * M);
    return 0;
}
