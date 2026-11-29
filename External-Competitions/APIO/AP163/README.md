# AP163 Gap

Source: [HKOI Online Judge — AP163](https://judge.hkoi.org/task/AP163) · APIO 2016 · Time limit: 1.000 s · Memory limit: 64 MB · Interactive task (C, C++, Pascal)

## Problem

There is a hidden strictly increasing sequence of N integers, 0 ≤ a_1 < a_2 < … < a_N ≤ 10^18, with 2 ≤ N ≤ 100000. Implement

```cpp
long long findGap(int T, int N);
```

returning the largest difference a_{i+1} − a_i between consecutive elements. The sequence can be probed only through

```cpp
void MinMax(long long s, long long t, long long *mn, long long *mx);
```

which sets *mn to the smallest a_i ≥ s and *mx to the largest a_j ≤ t — that is, the minimum and maximum of the hidden values inside [s, t] — or both to −1 if the interval contains no hidden value. (Calling it with s > t is a runtime error.)

Example: N = 4 with a = (2, 3, 6, 8); the answer is 3.

## Scoring

The total query cost M decides the score. Subtask 1 (30 points, T = 1): each MinMax call adds 1 to M; full score if M ≤ (N+1)/2. Subtask 2 (70 points, T = 2): a call on [s, t] adds k+1 to M, where k is the number of hidden values in the interval; full score for a test case if M ≤ 3N, with a decaying formula beyond that.

## Answer

[solution.cpp](solution.cpp) — one full-range query gives lo = a_1 and hi = a_N. The answer is at least d = max(1, (hi − lo)/(N − 1)); splitting [lo, hi] into consecutive blocks of length d, every gap inside a block is smaller than d, so only gaps between consecutive non-empty blocks can be maximal: scan the blocks, track the largest value seen so far, and maximise (block minimum − previous maximum). This uses about N + 2 queries and is exact for any input; under subtask 2's cost model its total is about 3N. Verified locally against a mock grader implementing the page's MinMax semantics: the example returns 3, and 300 random hidden arrays all return the true maximum gap.

---
*Statement summarised from the task page. Copyright APIO 2016 organizer. Task used under fair use as a license was not specified.*
