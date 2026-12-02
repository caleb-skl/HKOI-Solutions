// M1931 Subset Subset Subset Sum
// For each element x, define its level as the smallest i with
// x in S_i, or 4 if x is in none of the sets; f depends only on
// the level of x. The levels of the N elements are independent
// (each element independently chooses one of the 4 levels, and
// every combination gives a unique nested triple
// S_1 subset S_2 subset S_3), so for a fixed x and a fixed
// level there are 4^(N-1) triples. The total is therefore
// N * 4^(N-1) * (v_1 + v_2 + v_3 + v_4), at most about
// 1.05e10 for N = 10, which fits in 64 bits.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    long long sum = 0;
    for (int i = 0; i < 4; i++) {
        long long v;
        cin >> v;
        sum += v;
    }
    long long p = 1;
    for (long long i = 0; i < N - 1; i++) p *= 4;
    cout << N * p * sum << "\n";
    return 0;
}
