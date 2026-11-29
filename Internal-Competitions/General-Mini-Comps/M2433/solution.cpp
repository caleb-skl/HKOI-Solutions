#include <bits/stdc++.h>
using namespace std;

// M2433 Mind Reading (C++20 function task). Alice must communicate
// N (1 <= N <= 1e9) to Bob through the cards she picks; Bob sees
// the picked cards in the order they were picked (as in the worked
// example on the task page, where Bob receives [1, 2, 0] after
// Alice picked 1, then 2, then 0). So the picks form a sequence
// over an alphabet of size C, and N is simply written in base C:
// with L = the smallest length such that C^L > 10^9, Alice makes
// exactly L draws; each drawCards(C) returns the whole deck, and
// she picks the next digit of N (most significant first). Bob
// reads the L picked cards as a base-C number. The number of
// drawCards() calls is L — 30 for C = 2, 15 for C = 4, 4 for
// C = 256 — well under the 270 needed for full marks on the
// partial subtask.

// Provided by the judge's header (mindreading.h); declared here so
// the file also builds standalone with the mock grader below.
vector<int> drawCards(int k);
void pickCard(int x);

static int digitsNeeded(int C) {
    int L = 0;
    long long p = 1;
    while (p <= 1000000000LL) { p *= C; L++; }
    return L;
}

void alice(int C, int N) {
    int L = digitsNeeded(C);
    vector<int> dig(L);
    long long v = N;
    for (int i = L - 1; i >= 0; i--) { dig[i] = int(v % C); v /= C; }
    for (int i = 0; i < L; i++) {
        drawCards(C);
        pickCard(dig[i]);
    }
}

int bob(int C, int M, int X[]) {
    long long v = 0;
    for (int i = 0; i < M; i++) v = v * C + X[i];
    return int(v);
}

#ifdef LOCAL_TEST
// Mock grader in the style of the sample grader: deterministic
// pseudo-random draws; drawCards(k) returns a random k-subset of
// the deck, sorted. Cards may be picked only from the latest draw
// and at most once per draw in this mock (Alice's strategy only
// ever picks from the latest draw).
static mt19937 rng(20261129);
static vector<int> drawnNow;
static vector<char> pickedFromDraw;
static vector<int> picks;
static int drawCalls;
vector<int> drawCards(int k) {
    int C = 0;
    // deck size is stored globally by the mock main below
    extern int mockC;
    C = mockC;
    vector<int> deck(C);
    iota(deck.begin(), deck.end(), 0);
    for (int i = 0; i < k; i++) {
        int j = i + int(rng() % (C - i));
        swap(deck[i], deck[j]);
    }
    drawnNow.assign(deck.begin(), deck.begin() + k);
    sort(drawnNow.begin(), drawnNow.end());
    pickedFromDraw.assign(C, 0);
    drawCalls++;
    return drawnNow;
}
void pickCard(int x) {
    if (!binary_search(drawnNow.begin(), drawnNow.end(), x) || pickedFromDraw[x]) {
        cout << "Wrong Answer: illegal pick\n";
        exit(0);
    }
    pickedFromDraw[x] = 1;
    picks.push_back(x);
}
int mockC;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T, C;
    if (!(cin >> T >> C)) return 0;
    mockC = C;
    int worst = 0;
    for (int i = 0; i < T; i++) {
        int N; cin >> N;
        picks.clear(); drawCalls = 0;
        alice(C, N);
        worst = max(worst, drawCalls);
        int got = bob(C, (int)picks.size(), picks.data());
        if (got != N) {
            cout << "Wrong Answer: round " << i + 1 << " expected " << N << " got " << got << "\n";
            return 0;
        }
    }
    cout << "Accepted: " << worst << "\n";
    return 0;
}
#endif
