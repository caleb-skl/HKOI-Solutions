# I0501 - Divisor Game

Source: HKOI Judge — IOI 2005 "Divisor Game" (External Competitions / IOI). Grader/function task; the judge restricts submissions to C/C++/C/Pascal. Time limit 1.000 s; memory limit 32 MB.

## Problem

Alice picks K in [1, N] (N ≤ 1,000,000). Implement `play(N)`, which may ask questions through `isDivisibleBy(M)` (1 ≤ M ≤ N; returns 1 iff M divides K) and must return K. Let d(N) be the least worst-case number of questions any strategy can guarantee; a solution is judged correct if it never uses more than d(N) questions. There are no sample tests; the page gives a worked example for N = 1000 in which seven answers (divisible by 10 and 100, not by 1000, 200, 300, 500, 700) determine K = 100.

## Answer

See `solution.py` (Python port, oracle passed in). d(N) = π(N), the number of primes up to N: the lower bound follows because against the all-"no" answer sequence every prime p ≤ N must be asked outright (a prime candidate p can be eliminated only by asking M = p). The archived strategy matches the bound: ask the primes in increasing order, resolve each prime's exact exponent immediately after a "yes" (doubling probes plus binary search), and stop when the candidate set is a singleton. Verified exhaustively for every N ≤ 200 and every K (worst case = π(N) throughout), and on the adversarial families (K = 1, the largest primes, prime powers, primorials) up to N = 100,000, where K = 1 and large primes cost exactly π(N) while prime powers cost only a handful of questions.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2005 organizer. Task used under fair use as a license was not specified.
