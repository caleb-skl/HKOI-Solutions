# T163 Model Answer II

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T163). Function task; only C, C++ and Pascal are accepted. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An exam has 100,000 multiple-choice questions whose answers repeat with period 10: there is an unknown key of 10 characters over {A, B, C, D, X} (the sample grader builds its key from a 10-character string over exactly this alphabet, and answering X where the key has X counts as correct there). You implement `void take_exam()`, calling the grader's `answer(char c)` exactly 100,000 times (the answers, in order) and `int score()` at most 40 times; `score()` returns the number of correct answers entered so far and must not be called after all answers are entered. With s = final number correct and p = number of `score()` calls, the score is 0 if s < 25,000 or p > 40, and otherwise min(100, 36 · tan((s + 80000)π/362500)^{1/(p+1)^0.8} − 28).

## Answer

The strategy first learns the key, then answers everything with it. Phase 1 enters all-A, all-B, all-C and all-D blocks (10 answers each), scoring after each block, which yields the per-letter counts of the key (it stops early once the counts sum to 10; the X count is the remainder). Phase 2 takes the most frequent letter β as a baseline — an all-β block scores exactly count(β) — and determines the first nine positions one at a time: a block that is all-β except position j set to a test letter ℓ scores count(β) + [key_j = ℓ] − [key_j = β], so the difference from the baseline is +1, −1 or 0 and eliminates at least one candidate per test; letters whose remaining count is exhausted are skipped, a letter accounting for all remaining positions fills them at once, and the last position follows by elimination from the counts. Phase 3 answers all remaining questions with the recovered key (no further `score()` calls).

Validation: the solution was run against the page's sample grader (transcribed into a local harness) on 3,000 random keys over both {A,B,C,D} and {A,B,C,D,X}. The key was recovered exactly every time: worst case 23 `score()` calls (limit 40), at least 99,821 correct answers, final scores between 22.9 and (for degenerate keys) 100, mean ≈ 29.8. On the sample key CBADDABABC it uses 17 calls, gets 99,882 correct and scores ≈ 27.9. Nothing was submitted to the judge; solutions are written and tested locally only.
