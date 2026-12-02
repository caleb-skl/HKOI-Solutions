// M2113 Locating Light Poles
//
// N light poles stand at unknown integer positions in [-1e9, 1e9]
// (positions need not be distinct). The judge provides
// measure(x, y), the number of poles in the interval [x, y]; we must
// return all N positions, in any order.
//
// Recursive interval splitting driven by counts: split(l, r, cnt)
// already knows that [l, r] contains exactly cnt poles. If cnt == 0
// there is nothing to do; if l == r, all cnt poles sit at l, so l is
// appended cnt times (duplicates are preserved). Otherwise one call
// measure(l, mid) gives the left half's count c, and we recurse on
// [l, mid] with c and on [mid + 1, r] with cnt - c, so each internal
// node of the splitting tree costs exactly one measure call. The
// initial count comes from a single measure(-1e9, 1e9) call.
//
// The splitting tree has depth 31 (the range holds 2e9 + 1 integers),
// so recursion is safe. The number of measure calls equals the number
// of visited internal nodes and depends on how the poles are spread.
// Measured at N = 1e5: ~1.44 million calls for poles uniform over the
// whole street, ~100 thousand for poles on consecutive integers, 1033
// for poles clustered inside a width-1000 window, and just 32 when
// all poles share one position. The task page is inconsistent about
// the call budget (the statement says at most 2024 calls, while the
// scoring paragraph awards full marks up to 110000 and zero only
// above 1e6); see the README for the details. This plain splitting
// meets the 2024 figure only for tightly clustered inputs, and its
// uniform-spread count even exceeds the scoring paragraph's 1e6
// zero threshold — it is a correct reference solution, not a
// call-optimal one.
#include <vector>

int measure(int x, int y);

namespace {

std::vector<int> answer;

void split(long long l, long long r, int cnt) {
    if (cnt == 0) return;
    if (l == r) {
        for (int i = 0; i < cnt; i++) answer.push_back((int)l);
        return;
    }
    long long mid = l + (r - l) / 2;
    int left = measure((int)l, (int)mid);
    split(l, mid, left);
    split(mid + 1, r, cnt - left);
}

}  // namespace

std::vector<int> locate_light_poles(int N) {
    answer.clear();
    answer.reserve(N);
    const int LO = -1000000000;
    const int HI = 1000000000;
    int total = measure(LO, HI);  // equals N by the statement
    split(LO, HI, total);
    return answer;
}
