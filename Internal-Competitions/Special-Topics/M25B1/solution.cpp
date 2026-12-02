// M25B1 The Big Prize
// Function task (IOI 2017 "prize"): find the unique type-1
// box. ask(i) returns {L, R}: the numbers of strictly more
// expensive prizes to the left and right of box i. Write
// s(i) = L + R; s(i) depends only on the type of box i, and
// distinct types give distinct s values (type counts grow:
// each type is more than the square of the previous count).
// Key elimination: if s(l) == s(r) (same type) and L(l) ==
// L(r), then no box strictly between l and r is more
// expensive than that type, so the diamond is not inside.
// find_best recursively subdivides intervals whose endpoint
// signatures differ; a box with s == 0 is the diamond, and a
// box with s == 1 is a type-2 box whose {L, R} says on which
// side the diamond lies. The recursion only spends queries
// where the signature actually changes, which keeps the
// total far below the 10000 limit (non-diamond "rare" boxes
// number below ~480 by the growth condition).
#include <bits/stdc++.h>
using namespace std;

vector<int> ask(int i);

namespace {
int n_;
vector<int> L_, R_, S_;
vector<char> done_;
int answer_ = -1;
int loBound_ = 0, hiBound_ = 0;

void doAsk(int i) {
    if (done_[i]) return;
    done_[i] = 1;
    vector<int> a = ask(i);
    L_[i] = a[0];
    R_[i] = a[1];
    S_[i] = a[0] + a[1];
    if (S_[i] == 0) answer_ = i;
    if (S_[i] == 1) {
        if (a[0] == 1) hiBound_ = min(hiBound_, i - 1);
        else loBound_ = max(loBound_, i + 1);
    }
}

// Diamond is in [l, r]; ask(l) and ask(r) are done.
// Returns its position, or -1 if it is not inside.
int search(int l, int r) {
    if (answer_ != -1) return answer_;
    if (l > r) return -1;
    if (l == r) { doAsk(l); return S_[l] == 0 ? l : -1; }
    doAsk(l);
    doAsk(r);
    if (answer_ != -1) return answer_;
    if (S_[l] == S_[r] && L_[l] == L_[r]) return -1;  // interior eliminated
    if (r - l == 1) return -1;
    int mid = l + (r - l) / 2;
    doAsk(mid);
    if (answer_ != -1) return answer_;
    int left = search(l, mid);
    if (left != -1) return left;
    return search(mid, r);
}
}  // namespace

int find_best(int n) {
    n_ = n;
    L_.assign(n, 0);
    R_.assign(n, 0);
    S_.assign(n, 0);
    done_.assign(n, 0);
    answer_ = -1;
    loBound_ = 0;
    hiBound_ = n - 1;
    doAsk(0);
    if (answer_ == -1) doAsk(n - 1);
    if (answer_ != -1) return answer_;
    int res = search(max(loBound_, 0), min(hiBound_, n - 1));
    if (res != -1) return res;
    return answer_;  // set by some doAsk during the search
}
