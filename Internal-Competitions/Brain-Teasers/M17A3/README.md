# M17A3 A+B or A-B?

Source: Internal Competitions / Brain Teasers — M17A3 A+B or A-B? (2017 April Fool's Contest, author cmli). 1 s / 256 MB.

## Problem — as printed, and as deduced

No rule is printed; the title is the whole question. Input: two integers A and B (−100 ≤ A, B ≤ 100). Output: one integer. The five samples determine the rule:

- 4 2 → 6 (A+B, with A > B)
- 2 4 → −2 (A−B, with A < B)
- 7 6 → 13 (A+B)
- 6 7 → −1 (A−B)
- −3 −1 → −2 (A−B)

So: **if A > B output A + B, otherwise output A − B**. The case A = B never appears in the samples; the filed program puts it in the subtract branch (output 0), which is a guess documented here.

## Answer

`solution.cpp` implements the comparison rule and reproduces all five samples.

File: `solution.cpp` (C++17).
