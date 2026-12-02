// Dedicated solver for T224 case 8 (single colour, 5000x4998, K=50000).
#include <bits/stdc++.h>
using namespace std;
int N, M; long long Kglob;
vector<string> G;
struct Op { int r1, c1, r2, c2; char col; };
double scoreOf(const vector<Op>& ops) {
    vector<char> fin((size_t)N * M, '.');
    for (auto& o : ops)
        for (int r = o.r1; r <= o.r2; r++)
            for (int c = o.c1; c <= o.c2; c++) fin[(size_t)r * M + c] = o.col;
    long long match = 0;
    for (int r = 0; r < N; r++)
        for (int c = 0; c < M; c++) if (fin[(size_t)r * M + c] == G[r][c]) match++;
    double p = (double)match / ((double)N * M);
    return 100.0 * (1.0 - sqrt(max(0.0, 1.0 - p * p)));
}
int main() {
    const char* path = "/home/hatch/workspace/hkoi-solutions/t-batch5/ceiling/ceiling/ceiling8.in";
    ifstream in(path);
    in >> N >> M >> Kglob;
    string line; getline(in, line);
    G.resize(N);
    for (int r = 0; r < N; r++) getline(in, G[r]);
    char X = 0;
    for (auto& row : G) for (char ch : row) if (ch != '.') X = ch;
    vector<pair<double, vector<Op>>> results;
    results.push_back({0, {{0, 0, N - 1, M - 1, X}}});
    {   // positive-gain 24x24 blocks
        vector<Op> ops;
        int BS = 24;
        for (int r0 = 0; r0 < N; r0 += BS) {
            int r1 = min(N - 1, r0 + BS - 1);
            for (int c0 = 0; c0 < M; c0 += BS) {
                int c1 = min(M - 1, c0 + BS - 1);
                int gain = 0;
                for (int r = r0; r <= r1; r++) for (int c = c0; c <= c1; c++) gain += (G[r][c] == X) ? 1 : -1;
                if (gain > 0) ops.push_back({r0, c0, r1, c1, X});
            }
        }
        if ((long long)ops.size() <= Kglob) results.push_back({0, ops});
    }
    {   // maximal-rectangle greedy, area >= 400
        vector<array<int,4>> cand;
        cand.reserve(7000000);
        vector<int> h(M, 0), leftB(M), rightB(M), st;
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < M; c++) h[c] = (G[r][c] == X) ? h[c] + 1 : 0;
            st.clear();
            for (int c = 0; c < M; c++) { while (!st.empty() && h[st.back()] >= h[c]) st.pop_back(); leftB[c] = st.empty() ? -1 : st.back(); st.push_back(c); }
            st.clear();
            for (int c = M - 1; c >= 0; c--) { while (!st.empty() && h[st.back()] >= h[c]) st.pop_back(); rightB[c] = st.empty() ? M : st.back(); st.push_back(c); }
            for (int c = 0; c < M; c++) {
                if (!h[c]) continue;
                int w = rightB[c] - leftB[c] - 1;
                if ((long long)w * h[c] >= 400) cand.push_back({r - h[c] + 1, leftB[c] + 1, r, rightB[c] - 1});
            }
        }
        fprintf(stderr, "candidates: %zu\n", cand.size());
        sort(cand.begin(), cand.end(), [](const array<int,4>& A, const array<int,4>& B) {
            return (long long)(A[2]-A[0]+1)*(A[3]-A[1]+1) > (long long)(B[2]-B[0]+1)*(B[3]-B[1]+1);
        });
        vector<char> covered((size_t)N * M, 0);
        vector<Op> ops;
        for (auto& rc : cand) {
            if ((long long)ops.size() >= Kglob) break;
            long long area = (long long)(rc[2]-rc[0]+1)*(rc[3]-rc[1]+1);
            long long gain = 0;
            for (int r = rc[0]; r <= rc[2]; r++) {
                const char* cov = &covered[(size_t)r * M];
                for (int c = rc[1]; c <= rc[3]; c++) if (!cov[c]) gain++;
            }
            if (gain * 4 < area) continue;
            for (int r = rc[0]; r <= rc[2]; r++)
                for (int c = rc[1]; c <= rc[3]; c++) covered[(size_t)r * M + c] = 1;
            ops.push_back({rc[0], rc[1], rc[2], rc[3], X});
        }
        fprintf(stderr, "greedy ops: %zu\n", ops.size());
        results.push_back({0, ops});
    }
    double best = -1; const vector<Op>* bestOps = nullptr; const char* names[] = {"whole", "blocks", "greedy"};
    for (size_t i = 0; i < results.size(); i++) {
        double s = scoreOf(results[i].second);
        fprintf(stderr, "%s: ops=%zu score=%.3f\n", names[i], results[i].second.size(), s);
        if (s > best) { best = s; bestOps = &results[i].second; }
    }
    ofstream out("/home/hatch/workspace/hkoi-solutions/work-verify/t224/out/ceiling8.out");
    out << bestOps->size() << "\n";
    for (auto& o : *bestOps) out << o.r1 + 1 << ' ' << o.c1 + 1 << ' ' << o.r2 + 1 << ' ' << o.c2 + 1 << ' ' << o.col << "\n";
    printf("case 8: WROTE ceiling8.out score=%.3f ops=%zu\n", best, bestOps->size());
    return 0;
}
