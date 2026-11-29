#include <bits/stdc++.h>
using namespace std;

// M2552 The Last Puzzle (C++20 function task). A staircase board is
// given by its row lengths a_0 <= a_1 <= ... (row i has ones in its
// rightmost a_i cells). B (row lengths b) embeds into A iff rows
// r_0 < ... < r_{K-1} and columns c_0 < ... < c_{K-1} can be chosen
// with A[r_i][c_j] = B[i][j] throughout. Group B's rows by equal b
// value beta_g with group lengths len_g and jumps
// Delta_g = beta_g - beta_{g-1}. The embedding exists iff rows can be
// chosen group by group, greedily taking the earliest rows, so that
// the first row of group g has a-value at least Delta_g more than the
// last row of group g-1, and finally N - (last chosen a-value) >=
// K - beta_{last}. The columns are then forced into intervals by the
// chosen rows and are filled greedily from the left.

static int Gn;
static vector<int> Ga; // row lengths of A, non-decreasing

void report_answer(vector<int> r, vector<int> c);

void init(int N, vector<int> A) {
    Gn = N;
    Ga = A;
}

bool query(int K, vector<int> B) {
    // group B's rows
    vector<int> beta, len;
    for (int i = 0; i < K; i++) {
        if (i > 0 && B[i] == B[i - 1]) len.back()++;
        else { beta.push_back(B[i]); len.push_back(1); }
    }
    int G = beta.size();
    vector<int> rows;
    rows.reserve(K);
    int ptr = 0;          // next row index that may be taken
    long long prevLast = 0; // a-value of the last row of previous group
    for (int g = 0; g < G; g++) {
        long long delta = beta[g] - (g > 0 ? beta[g - 1] : 0);
        long long need = prevLast + delta;
        int start = max(ptr, (int)(lower_bound(Ga.begin(), Ga.end(), (int)min<long long>(need, INT_MAX)) - Ga.begin()));
        if (start + len[g] > Gn) return false;
        if (Ga[start] < need) return false; // no row >= need left
        for (int t = 0; t < len[g]; t++) rows.push_back(start + t);
        prevLast = Ga[start + len[g] - 1];
        ptr = start + len[g];
    }
    if (Gn - prevLast < K - beta.back()) return false;
    // columns: t_i = N - a_{r_i}; for column j, with T = K - j, let
    // i_j = first index with B[i] >= T (or K if none).
    vector<int> cols;
    cols.reserve(K);
    int prevC = -1;
    for (int j = 0; j < K; j++) {
        int T = K - j;
        int ij = (int)(lower_bound(B.begin(), B.end(), T) - B.begin());
        int L, U;
        if (ij >= K) { L = 0; U = Gn - Ga[rows[K - 1]] - 1; }
        else {
            L = Gn - Ga[rows[ij]];
            U = (ij == 0) ? Gn - 1 : Gn - Ga[rows[ij - 1]] - 1;
        }
        int c = max(L, prevC + 1);
        if (c > U) return false;
        cols.push_back(c);
        prevC = c;
    }
    report_answer(rows, cols);
    return true;
}

#ifdef LOCAL_TEST
// Mock grader in the page's sample format; validates any reported
// embedding directly against the staircase definition and prints the
// reported sequences (or -1), one line per query.
static vector<int> repR, repC;
void report_answer(vector<int> r, vector<int> c) { repR = r; repC = c; }
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    init(N, A);
    int Q; cin >> Q;
    for (int q = 0; q < Q; q++) {
        int K; cin >> K;
        vector<int> B(K);
        for (int i = 0; i < K; i++) cin >> B[i];
        repR.clear(); repC.clear();
        bool ok = query(K, B);
        if (!ok) { cout << -1 << "\n"; continue; }
        // validate
        bool valid = (int)repR.size() == K && (int)repC.size() == K;
        for (int i = 0; i < K && valid; i++) {
            if (repR[i] < 0 || repR[i] >= N || repC[i] < 0 || repC[i] >= N) valid = false;
            if (i && (repR[i] <= repR[i - 1] || repC[i] <= repC[i - 1])) valid = false;
        }
        for (int i = 0; i < K && valid; i++)
            for (int j = 0; j < K && valid; j++) {
                int aval = (repC[j] >= N - A[repR[i]]) ? 1 : 0;
                int bval = (j >= K - B[i]) ? 1 : 0;
                if (aval != bval) valid = false;
            }
        if (!valid) { cout << "Wrong Answer\n"; return 0; }
        for (int i = 0; i < K; i++) cout << repR[i] << ' ';
        for (int j = 0; j < K; j++) cout << repC[j] << (j + 1 == K ? '\n' : ' ');
    }
    return 0;
}
#endif
