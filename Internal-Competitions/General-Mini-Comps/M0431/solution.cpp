// M0431 Simulators (interactive)
// Exactly M of N programs are correct, M > N/2.  A test
// "T B A" lets B judge A: a correct B answers truthfully, a
// buggy B answers arbitrarily.  Find all correct programs.
//
// Phase 1 -- find one correct program.  Programs are grouped
// into same-type groups, each with a representative and a
// weight (group size).  Matching two groups via both test
// directions has four outcomes (a, b = the representatives):
//   (T,T): the groups have the same type (a mixed pair would
//          force an F from the correct side) -- merge them.
//   (F,T): b is certainly buggy (b correct would make b's
//          verdict on a truthful, and a's F rules out both
//          correct) -- discard b's whole group.
//   (T,F): symmetrically discard a's whole group.
//   (F,F): the groups are not both correct; cancel the
//          smaller weight from both (Boyer-Moore style).
// Throughout, (total correct weight) - (total buggy weight)
// never drops below its initial value 2M - N >= 1, so the
// last surviving group is correct and its representative is
// a correct program.  At most N-1 matches, 2 tests each.
// Phase 2 -- the champion tests every other program
// (N-1 tests); its verdicts are truthful, giving exactly the
// M correct programs.  Total tests <= 3N - 3, inside the 4N
// cap (the <= 3N scoring band or better).
#include <bits/stdc++.h>
using namespace std;

int N, M;
long long testCount = 0;

bool ask(int tester, int tested) {
    cout << "T " << tester << ' ' << tested << "\n" << flush;
    testCount++;
    char c;
    cin >> c;
    return c == 'T';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> M)) return 0;
    deque<pair<int, long long>> reps; // (representative, weight)
    for (int i = 1; i <= N; i++) reps.push_back({i, 1});
    while (reps.size() >= 2) {
        auto [a, wa] = reps.front(); reps.pop_front();
        auto [b, wb] = reps.front(); reps.pop_front();
        bool ab = ask(a, b); // a tests b
        bool ba = ask(b, a); // b tests a
        if (ab && ba) {
            reps.push_back({a, wa + wb}); // same type: merge
        } else if (!ab && ba) {
            reps.push_back({a, wa}); // b's group is all buggy: discard it
        } else if (ab && !ba) {
            reps.push_back({b, wb}); // a's group is all buggy: discard it
        } else {
            // (F,F): cancel the smaller weight from both
            if (wa > wb) reps.push_back({a, wa - wb});
            else if (wb > wa) reps.push_back({b, wb - wa});
            // equal weights: both groups cancel out
        }
    }
    int champion = reps.front().first;
    vector<int> correct;
    correct.push_back(champion);
    for (int x = 1; x <= N; x++) {
        if (x == champion) continue;
        if (ask(champion, x)) correct.push_back(x);
    }
    cout << "R";
    for (int id : correct) cout << ' ' << id;
    cout << "\n" << flush;
    return 0;
}
