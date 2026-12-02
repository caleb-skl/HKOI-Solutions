// M1313 Bookstack
// Stack with three operations: push a book, pop the top book, and
// reverse the top K books (or the whole stack if smaller). Up to 1e6
// actions and K up to 1e6, so a flip must be lazy. The stack is kept
// as two parts:
//   - a bottom part stored in a deque with a direction flag, and
//   - a top buffer holding at most K books (a deque with its own
//     direction flag).
// A flip of the top min(K, size) books only ever involves the top
// buffer plus possibly part of the bottom part's top end; the classic
// two-deque representation with lazy reversal flags gives amortised
// O(1) per operation: pushing and popping touch the top buffer, and
// a flip toggles direction flags and swaps roles of the two parts
// after moving at most K elements between them -- each element moves
// O(1) times per flip it participates in, and an element only moves
// when a flip reaches it, which the buffer bound keeps amortised.
// Implementation detail: we keep the whole stack in one deque `dq`
// representing the stack from bottom to top in logical order, plus a
// lazy flag `rev` for the top segment only. Simpler and fast enough:
// store the stack as two deques A (bottom segment) and B (top
// segment, |B| <= K) with reversal flags ra, rb. Logical stack =
// A followed by B (each read in its flag direction).
#include <bits/stdc++.h>
using namespace std;

// A deque of ints with a lazy reversal flag; logical order is
// front-to-back when rev == false, back-to-front when rev == true.
struct LazyDeque {
    deque<int> d;
    bool rev = false;
    size_t size() const { return d.size(); }
    bool empty() const { return d.empty(); }
    void pushTop(int x) { // logical top end
        if (rev) d.push_front(x); else d.push_back(x);
    }
    void pushBottom(int x) {
        if (rev) d.push_back(x); else d.push_front(x);
    }
    int popTop() {
        int x;
        if (rev) { x = d.front(); d.pop_front(); }
        else { x = d.back(); d.pop_back(); }
        return x;
    }
    int popBottom() {
        int x;
        if (rev) { x = d.back(); d.pop_back(); }
        else { x = d.front(); d.pop_front(); }
        return x;
    }
    int top() const { return rev ? d.front() : d.back(); }
    void flip() { rev = !rev; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long K;
    if (!(cin >> K)) return 0;
    LazyDeque A, B; // logical stack = A (bottom) then B (top); |B| <= K
    long long total = 0;
    auto rebalance = [&]() {
        // ensure B holds the top min(K, total) books
        while ((long long)B.size() > K) {
            A.pushTop(B.popBottom());
        }
        while ((long long)B.size() < K && !A.empty()) {
            B.pushBottom(A.popTop());
        }
    };
    long long x;
    while (cin >> x) {
        if (x == 0) break;
        if (x > 0) {
            B.pushTop((int)x);
            total++;
            if ((long long)B.size() > K) A.pushTop(B.popBottom());
        } else if (x == -1) {
            if (B.empty()) rebalance();
            int v = B.popTop();
            total--;
            cout << v << '\n';
        } else if (x == -2) {
            // flip the top min(K, total) books = exactly the contents
            // of B (after ensuring B holds the top min(K,total))
            if ((long long)B.size() < K) rebalance();
            B.flip();
        }
    }
    return 0;
}
