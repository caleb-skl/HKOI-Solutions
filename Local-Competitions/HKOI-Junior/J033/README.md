# J033 Goldbach's Conjecture

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J033). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given n (4 ≤ n ≤ 10,000,000), write it as a sum of two primes p1 ≤ p2, choosing the pair with minimum difference p2 − p1.

## Answer

Sieve up to n, then walk p1 down from n/2 until both p1 and n − p1 are prime — the first hit is the pair closest to n/2, i.e. of minimum difference. (For odd n the only possible pair is 2 + (n−2), which the same walk finds when it exists.)

Validation: the sample reproduces (16 = 5 + 11), and 40 random even n up to 100,000 agree with an independent sieve check including minimality of the difference. Nothing was submitted to the judge; solutions are written and tested locally only.
