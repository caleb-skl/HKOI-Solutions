#include <bits/stdc++.h>
using namespace std;

// M2533 Hidden Boxes (hidden mode). The field is a set of column
// stacks; dropping a box on column c raises its height by 1, and then
// every complete row clears (all heights drop by the minimum height).
// Only the maximum height can be observed, via height().
//
// Strategy: measure every column exactly. While some other column is
// still empty, dropping into column c never triggers a clear, so the
// maximum stays put until c itself rises above it: the moment
// height() exceeds the previous maximum, c's current height is that
// new maximum. The exception is the unique empty column: dropping
// into it completes a row, every column drops by 1, and height()
// decreases instead - which identifies it as the zero column. If the
// initial maximum is too close to H, the field is first lowered:
// dropping into every empty column and then into the known one
// triggers exactly one clear (the maximum drops by 1), and repeating
// this brings the maximum down to a safe level. Once all heights are
// known, raise every non-zero column to the maximum, then drop into
// the zero column that many times; each drop clears one row, and the
// last one empties the field.

void drop(int c);
int height();

void play(int H, int W) {
    vector<long long> cur(W, -1);
    vector<char> known(W, 0);
    int Mcur = height();
    if (Mcur == 0) return;
    int z = -1;
    const int SAFE = H - W - 1;
    if (Mcur > SAFE) {
        // Probe round: find an empty column (its drop clears a row and
        // the maximum falls). The triggering column is always an empty
        // one, so the fall is always observable.
        for (int c = 0; c < W && z < 0; c++) {
            int prev = Mcur;
            drop(c);
            int m = height();
            if (m == 0) return;
            if (m < prev) { z = c; cur[c] = 0; known[c] = 1; }
            Mcur = m;
        }
        // Lower the field until the maximum is safe.
        vector<int> Z = {z};
        vector<char> inZ(W, 0);
        inZ[z] = 1;
        while (Mcur > SAFE) {
            bool cleared = false;
            for (int c : Z) {
                int prev = Mcur;
                drop(c);
                int m = height();
                if (m == 0) return;
                if (m < prev) { cleared = true; Mcur = m; break; }
                Mcur = m;
            }
            if (cleared) continue;
            for (int c = 0; c < W && !cleared; c++) {
                if (inZ[c]) continue;
                int prev = Mcur;
                drop(c);
                int m = height();
                if (m == 0) return;
                if (m < prev) { Z.push_back(c); inZ[c] = 1; cleared = true; }
                Mcur = m;
            }
        }
    }
    // Measure every remaining column.
    for (int c = 0; c < W; c++) {
        if (known[c]) continue;
        while (true) {
            int prev = Mcur;
            drop(c);
            int m = height();
            if (m == 0) return; // cleared mid-measurement
            if (m > prev) {
                cur[c] = m; // c just rose to the new maximum
                known[c] = 1;
                Mcur = m;
                break;
            }
            if (m < prev) {
                // a row cleared: c was the unique empty column
                z = c;
                cur[c] = 0;
                known[c] = 1;
                for (int j = 0; j < W; j++)
                    if (known[j] && j != c) cur[j]--;
                Mcur = m;
                break;
            }
            Mcur = m;
        }
    }
    // Equalise, then drain through the empty column.
    int v = Mcur;
    for (int c = 0; c < W; c++) {
        if (c == z) continue;
        for (long long t = cur[c]; t < v; t++) drop(c);
    }
    for (int t = 0; t < v; t++) drop(z);
}

#ifdef LOCAL_TEST
static vector<int> heights_;
static int H_, W_, calls_;
void drop(int c) {
    if (heights_[c] >= H_) {
        printf("Wrong Answer: dropped onto a full column\n");
        exit(0);
    }
    heights_[c]++;
    int m = *min_element(heights_.begin(), heights_.end());
    if (m > 0) for (int &x : heights_) x -= m;
}
int height() {
    calls_++;
    return *max_element(heights_.begin(), heights_.end());
}
int main() {
    if (!(cin >> H_ >> W_)) return 0;
    heights_.assign(W_, 0);
    for (int i = 0; i < W_; i++) cin >> heights_[i];
    play(H_, W_);
    if (all_of(heights_.begin(), heights_.end(), [](int x) { return x == 0; }))
        printf("Accepted: %d\n", calls_);
    else
        printf("Wrong Answer: field not cleared\n");
    return 0;
}
#endif
