# I0111 - Mobile Phones

Source: HKOI Judge — IOI 2001 "Mobile Phones" (External Competitions / IOI). Grader/function task. Time limit 1.000 s; memory limit 5 MB (main version).

## Problem

An S × S grid of squares (coordinates 0 to S−1 in both axes, S ≤ 1024) starts with 0 phones in every square. Implement `init(S)`, called once first; `update(X, Y, A)`, which adds A (possibly negative) to square (X, Y), the count never dropping below 0; and `sum(L, B, R, T)`, which returns the total number of phones in the squares (X, Y) with L ≤ X ≤ R and B ≤ Y ≤ T. At most 60,002 instructions are issued.

Sample run: init(4); update(1, 2, 3); sum(0, 0, 2, 2) → 3; update(1, 1, 2); update(1, 2, −1); sum(1, 1, 2, 3) → 4.

## Answer

See `solution.py`: a 2-D Fenwick tree behind the three functions. Verified on the sample run and against a naive grid on random operation sequences.

Notes on the page: its prose gloss of the sum range ("T ≤ Y ≤ B") contradicts its own sample run, which only works with B ≤ Y ≤ T as archived here. The judge also intermittently serves a different, internally inconsistent phone-number/connectivity grader under this task ID (its sample run queries phones that were never created); the coherent IOI 2001 task above is the one archived.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
