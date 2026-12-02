// Tiled driver for T224 case 10. Mode "tile R C": solve one 1000x1000 tile,
// write ops (global coords) to tile_R_C.ops. Mode "reduce": load all tile ops,
// reduceOps to K, score, write ceiling10.out.
#define main solver_main_unused
#include "solve.cpp"
#undef main
static void loadCase() {
    ifstream in("/home/hatch/workspace/hkoi-solutions/t-batch5/ceiling/ceiling/ceiling10.in");
    in >> N >> M >> Kglob;
    string line; getline(in, line);
    G.resize(N);
    for (int r = 0; r < N; r++) getline(in, G[r]);
}
int main(int argc, char** argv) {
    loadCase();
    string mode = argc > 1 ? argv[1] : "";
    if (mode == "tile") {
        int tr = atoi(argv[2]), tc0 = atoi(argv[3]);
        const int T = 1000;
        int tn = min(T, N - tr), tm = min(T, M - tc0);
        SolverA sa;
        sa.g.assign(G.begin() + tr, G.begin() + tr + tn);
        for (auto& row : sa.g) row = row.substr(tc0, tm);
        sa.gn = tn; sa.gm = tm;
        sa.nodeBudget = 800000;
        sa.solve(0, 0, tn - 1, tm - 1, '.', true);
        vector<Op> ops;
        sa.emit(0, 0, tn - 1, tm - 1, '.', ops);
        char path[256];
        snprintf(path, sizeof path, "/home/hatch/workspace/hkoi-solutions/work-verify/t224/tile_%d_%d.ops", tr, tc0);
        ofstream out(path);
        for (auto& o : ops) out << o.r1 + tr << ' ' << o.c1 + tc0 << ' ' << o.r2 + tr << ' ' << o.c2 + tc0 << ' ' << o.col << "\n";
        printf("tile (%d,%d): %zu ops written\n", tr, tc0, ops.size());
        return 0;
    }
    if (mode == "reduce") {
        vector<Op> all;
        const int T = 1000;
        for (int tr = 0; tr < N; tr += T) for (int tc0 = 0; tc0 < M; tc0 += T) {
            char path[256];
            snprintf(path, sizeof path, "/home/hatch/workspace/hkoi-solutions/work-verify/t224/tile_%d_%d.ops", tr, tc0);
            ifstream tin(path);
            Op o; char col;
            long long before = all.size();
            while (tin >> o.r1 >> o.c1 >> o.r2 >> o.c2 >> col) { o.col = col; all.push_back(o); }
            fprintf(stderr, "loaded (%d,%d): %lld ops (total %zu)\n", tr, tc0, (long long)all.size() - before, all.size());
        }
        if ((long long)all.size() > Kglob) {
            fprintf(stderr, "reducing %zu -> %lld\n", all.size(), Kglob);
            all = reduceOps(all, Kglob);
        }
        long long match = 0;
        double s = scoreOf(all, match);
        ofstream out("/home/hatch/workspace/hkoi-solutions/work-verify/t224/out/ceiling10.out");
        out << all.size() << "\n";
        for (auto& o : all) out << o.r1 + 1 << ' ' << o.c1 + 1 << ' ' << o.r2 + 1 << ' ' << o.c2 + 1 << ' ' << o.col << "\n";
        printf("case 10: WROTE ceiling10.out score=%.3f ops=%zu match=%lld/%lld\n", s, all.size(), match, (long long)N * M);
        return 0;
    }
    fprintf(stderr, "usage: solve10 tile R C | reduce\n");
    return 1;
}
